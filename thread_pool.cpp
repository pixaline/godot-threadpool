#include "thread_pool.h"

void ThreadPool::_thread_func(void *p_user) {
	ThreadPool *tp = static_cast<ThreadPool *>(p_user);
	tp->_run();
}

void ThreadPool::_run() {
	while (true) {
		semaphore.wait();

		mutex.lock();
		if (!running && queue.empty()) {
			mutex.unlock();
			break;
		}
		if (queue.empty()) {
			mutex.unlock();
			continue;
		}
		Task task = queue.front()->get();
		queue.pop_front();
		mutex.unlock();

		if (task.target && ObjectDB::get_instance(task.target->get_instance_id())) {
			Variant::CallError err;
			const Variant *args[1] = { &task.userdata };
			task.target->call(task.method, args, 1, err);
		}
	}
}

void ThreadPool::push(Object *p_target, const StringName &p_method, const Variant &p_userdata) {
	ERR_FAIL_COND(!running);
	mutex.lock();
	Task t;
	t.target = p_target;
	t.method = p_method;
	t.userdata = p_userdata;
	queue.push_back(t);
	mutex.unlock();
	semaphore.post();
}

void ThreadPool::start(int p_thread_count) {
	ERR_FAIL_COND(running);
	ERR_FAIL_COND(p_thread_count < 1);
	running = true;
	for (int i = 0; i < p_thread_count; i++) {
		Thread *t = memnew(Thread);
		t->start(_thread_func, this);
		threads.push_back(t);
	}
}

void ThreadPool::finish() {
	if (!running) return;

	mutex.lock();
	running = false;
	mutex.unlock();

	// Wake all threads so they can exit
	for (int i = 0; i < threads.size(); i++) {
		semaphore.post();
	}

	for (int i = 0; i < threads.size(); i++) {
		threads[i]->wait_to_finish();
		memdelete(threads[i]);
	}
	threads.clear();
}

void ThreadPool::_bind_methods() {
	ClassDB::bind_method(D_METHOD("push", "target", "method", "userdata"), &ThreadPool::push, DEFVAL(Variant()));
	ClassDB::bind_method(D_METHOD("start", "thread_count"), &ThreadPool::start, DEFVAL(1));
	ClassDB::bind_method(D_METHOD("finish"), &ThreadPool::finish);
}

ThreadPool::~ThreadPool() {
	finish();
}
