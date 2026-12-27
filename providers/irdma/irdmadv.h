/* SPDX-License-Identifier: GPL-2.0 or Linux-OpenIB */

#ifndef _IRDMA_DV_H_
#define _IRDMA_DV_H_

#include <infiniband/verbs.h>

#ifdef __cplusplus
extern "C" {
#endif

struct irdmadv_device_attr {
	uint64_t comp_mask;
	uint8_t hw_rev;
	uint8_t reserved[7];
};

int irdmadv_query_device(struct ibv_context *context,
			 struct irdmadv_device_attr *attr, size_t attr_size);

enum irdmadv_db_offset {
	IRDMADV_DB_SQ_OFFSET = 0,
	IRDMADV_DB_CQ_ARM_OFFSET = 64,
};

int irdmadv_export_db_dmabuf_fd(struct ibv_context *context);

#ifdef __cplusplus
}
#endif

#endif /* _IRDMA_DV_H_ */
