#ifndef THREAD_POOL_H
#define THREAD_POOL_H

#include "core/object.h"
#include "core/os/mutex.h"
#include "core/os/semaphore.h"
#include "core/os/thread.h"
#include "core/reference.h"
#include "core/variant.h"
#include "core/vector.h"

class ThreadPool : public Object {
	GDCLASS(ThreadPool, Object);

	struct Task {
		Object *target = nullptr;
		StringName method;
		Variant userdata;
	};

	Mutex mutex;
	Semaphore semaphore;
	Vector<Thread *> threads;
	bool running = false;
	List<Task> queue;

	static void _thread_func(void *p_user);
	void _run();

protected:
	static void _bind_methods();

public:
	void push(Object *p_target, const StringName &p_method, const Variant &p_userdata = Variant());
	void start(int p_thread_count = 1);
	void finish();

	ThreadPool() {}
	~ThreadPool();
};

#endif // THREAD_POOL_H
