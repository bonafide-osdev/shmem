all:
	@$(MAKE) -C shmem1 all
	@$(MAKE) -C shmem2 all

install:
	@$(MAKE) -C shmem1 install
	@$(MAKE) -C shmem2 install

install-dev:
	@$(MAKE) -C shmem1 install-dev
	@$(MAKE) -C shmem2 install-dev
