/* SPDX-License-Identifier: GPL-2.0 or Linux-OpenIB */

#ifndef _IRDMA_DV_H_
#define _IRDMA_DV_H_

#include <infiniband/verbs.h>

#ifdef __cplusplus
extern "C" {
#endif

enum irdmadv_db_offset {
	IRDMADV_DB_SQ_OFFSET = 0,
	IRDMADV_DB_CQ_ARM_OFFSET = 64,
};

int irdmadv_export_db_dmabuf_fd(struct ibv_context *context);

#ifdef __cplusplus
}
#endif

#endif /* _IRDMA_DV_H_ */
