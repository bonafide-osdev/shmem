// This is the second part of the shared memory test - see shmem1

#include "os.h"
#include "locks.h"
#include "diag.h"

struct shared {
	lock lock;
	int i;
};

void entry(void) {
        set_ipc_name("shmem2");

		struct shared * shared = virt_alloc(sizeof(struct shared));

		while(1) {
			// Receive the IPC. We don't care about the code or who it's from
			receive_ipc(NULL, NULL, NULL, 0, shared, sizeof(struct shared));

			// Now grab the lock
			grab_lock(&shared->lock);
			if (shared->i % 100 == 0)
				print("shmem2: %d\n", shared->i);			
			release_lock(&shared->lock);
		}

		virt_free(shared, sizeof(struct shared));
}
