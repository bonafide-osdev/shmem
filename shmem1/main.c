// This is a test of shared memory
// We send a piece of shared memory which has a lock and a number
// on it. We grab the lock, write the number, release the lock
// and send an IPC to shmem2, which grabs the lock and puts the 
// number onto the screen and releases the lock.
// Even though we only use 8 bytes of data, the shared memory is
// still a whole page (4KB), so for small amounts of data it's
// probably better to send copied data instead of shared memory
// (and it will be easier to make network transparent, as well)

#include "os.h"
#include "locks.h"

struct shared {
	lock lock;
	int i;
};

void entry(void) {
        set_ipc_name("shmem1");

		// Don't use malloc for shared memory
		struct shared * shared = virt_alloc(sizeof(struct shared));
		shared->lock = initial_lock;
		shared->i = 0;

		// Look for the other process
		thread_num shmem2 = { INVALID_PID, INVALID_TID };

		do {
			shmem2 = find_ipc_name("shmem2");
			i_give_up();
		} while (shmem2.pid == INVALID_PID);

		while(1) {
			grab_lock(&shared->lock);
			shared->i ++;
			release_lock(&shared->lock);
			send_ipc(shmem2, 0, NULL, 0, shared, sizeof(struct shared));

			// Wait for a response (so we only update the shmem once shmem2 has it)
			receive_ipc_from(shmem2, NULL, NULL, 0, NULL, 0);
		}

		// Not that we'll ever reach here, but...
		virt_free(shared, sizeof(struct shared));
}
