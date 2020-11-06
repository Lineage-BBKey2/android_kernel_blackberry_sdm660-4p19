// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (c) 2020 Facebook
 * Copyright 2020 Google LLC.
 */

#include <linux/bpf_local_storage.h>
#include <linux/pid.h>
#include <linux/sched/task.h>

DEFINE_BPF_STORAGE_CACHE(task_cache);

static struct bpf_local_storage __rcu **task_storage_ptr(void *owner)
{
	struct task_struct *task = owner;

	return &task->bpf_storage;
}

static struct bpf_local_storage_data *
task_storage_lookup(struct task_struct *task, struct bpf_map *map, bool cache)
{
	struct bpf_local_storage *storage = rcu_dereference(task->bpf_storage);

	if (!storage)
		return NULL;
	return bpf_local_storage_lookup(storage,
					(struct bpf_local_storage_map *)map,
					cache);
}

void bpf_task_storage_free(struct task_struct *task)
{
	struct bpf_local_storage_elem *selem;
	struct bpf_local_storage *local_storage;
	bool free_task_storage = false;
	struct hlist_node *n;

	rcu_read_lock();

	local_storage = rcu_dereference(task->bpf_storage);
	if (!local_storage) {
		rcu_read_unlock();
		return;
	}

	/* Syscall users hold a task reference. Only map destruction
	 * can unlink an element concurrently with the last task put.
	 */
	raw_spin_lock_bh(&local_storage->lock);
	hlist_for_each_entry_safe(selem, n, &local_storage->list, snode) {
		/* Always unlink from map before unlinking from
		 * local_storage.
		 */
		bpf_selem_unlink_map(selem);
		free_task_storage = bpf_selem_unlink_storage_nolock(
			local_storage, selem, false);
	}
	raw_spin_unlock_bh(&local_storage->lock);
	rcu_read_unlock();

	/* free_task_storage should always be true as long as
	 * local_storage->list was non-empty.
	 */
	if (free_task_storage)
		kfree_rcu(local_storage, rcu);
}

static struct task_struct *task_storage_get_task(const void *key)
{
	unsigned int flags;
	struct task_struct *task;
	struct pid *pid;

	pid = pidfd_get_pid(*(const int *)key, &flags);
	if (IS_ERR(pid))
		return ERR_CAST(pid);

	task = get_pid_task(pid, PIDTYPE_PID);
	put_pid(pid);
	return task ? task : ERR_PTR(-ENOENT);
}

static void *bpf_pid_task_storage_lookup_elem(struct bpf_map *map, void *key)
{
	struct bpf_local_storage_data *sdata;
	struct task_struct *task = task_storage_get_task(key);

	if (IS_ERR(task))
		return ERR_CAST(task);

	/* The syscall holds RCU through the copy of the returned value. */
	sdata = task_storage_lookup(task, map, true);
	put_task_struct(task);
	return sdata ? sdata->data : NULL;
}

static int bpf_pid_task_storage_update_elem(struct bpf_map *map, void *key,
					    void *value, u64 flags)
{
	struct bpf_local_storage_data *sdata;
	struct task_struct *task = task_storage_get_task(key);

	if (IS_ERR(task))
		return PTR_ERR(task);

	sdata = bpf_local_storage_update(task,
					(struct bpf_local_storage_map *)map,
					value, flags);
	put_task_struct(task);
	return PTR_ERR_OR_ZERO(sdata);
}

static int bpf_pid_task_storage_delete_elem(struct bpf_map *map, void *key)
{
	struct bpf_local_storage_data *sdata;
	struct task_struct *task = task_storage_get_task(key);
	int ret = -ENOENT;

	if (IS_ERR(task))
		return PTR_ERR(task);

	sdata = task_storage_lookup(task, map, false);
	if (sdata) {
		bpf_selem_unlink(SELEM(sdata));
		ret = 0;
	}
	put_task_struct(task);
	return ret;
}

static int task_storage_map_alloc_check(union bpf_attr *attr)
{
	if (attr->map_flags & BPF_F_CLONE)
		return -EINVAL;
	return bpf_local_storage_map_alloc_check(attr);
}

static int notsupp_get_next_key(struct bpf_map *map, void *key, void *next_key)
{
	return -ENOTSUPP;
}

static struct bpf_map *task_storage_map_alloc(union bpf_attr *attr)
{
	struct bpf_local_storage_map *smap;

	smap = bpf_local_storage_map_alloc(attr);
	if (IS_ERR(smap))
		return ERR_CAST(smap);

	smap->cache_idx = bpf_local_storage_cache_idx_get(&task_cache);
	return &smap->map;
}

static void task_storage_map_free(struct bpf_map *map)
{
	struct bpf_local_storage_map *smap;

	smap = (struct bpf_local_storage_map *)map;
	bpf_local_storage_cache_idx_free(&task_cache, smap->cache_idx);
	bpf_local_storage_map_free(smap);
}

static int task_storage_map_btf_id;
const struct bpf_map_ops task_storage_map_ops = {
	.map_alloc_check = task_storage_map_alloc_check,
	.map_alloc = task_storage_map_alloc,
	.map_free = task_storage_map_free,
	.map_get_next_key = notsupp_get_next_key,
	.map_lookup_elem_sys_only = bpf_pid_task_storage_lookup_elem,
	.map_update_elem = bpf_pid_task_storage_update_elem,
	.map_delete_elem = bpf_pid_task_storage_delete_elem,
	.map_check_btf = bpf_local_storage_map_check_btf,
	.map_btf_name = "bpf_local_storage_map",
	.map_btf_id = &task_storage_map_btf_id,
	.map_owner_storage_ptr = task_storage_ptr,
};
