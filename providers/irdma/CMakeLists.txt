# SPDX-License-Identifier: (GPL-2.0 OR Linux-OpenIB)
# Copyright (c) 2019, Intel Corporation.

rdma_shared_provider(irdma libirdma.map
  1 1.0.${PACKAGE_VERSION}
  dv.c
  uk.c
  umain.c
  uverbs.c
)

publish_headers(infiniband
  irdmadv.h
)

rdma_pkg_config("irdma" "libibverbs" "${CMAKE_THREAD_LIBS_INIT}")
