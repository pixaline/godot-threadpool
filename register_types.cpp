#include "register_types.h"
#include "core/class_db.h"
#include "thread_pool.h"

void register_thread_pool_types() {
	ClassDB::register_class<ThreadPool>();
}

void unregister_thread_pool_types() {}
