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

struct irdmadv_cq_attr {
	uint64_t comp_mask;
	void *buf;
	uint64_t *shadow_area;
	uint32_t *arm_db;
	uint32_t entry_size;
	uint32_t num_entries;
	uint32_t cq_id;
	uint8_t reserved[4];
};

int irdmadv_query_cq(struct ibv_cq *cq, struct irdmadv_cq_attr *attr,
		     size_t attr_size);

struct irdmadv_qp_attr {
	uint64_t comp_mask;
	void *sq_buf;
	void *rq_buf;
	uint64_t *shadow_area;
	uint32_t *sq_db;
	uint32_t sq_quantum_size;
	uint32_t sq_num_quanta;
	uint32_t sq_head;
	uint32_t rq_entry_size;
	uint32_t rq_num_entries;
	uint8_t reserved[4];
};

int irdmadv_query_qp(struct ibv_qp *qp, struct irdmadv_qp_attr *attr,
		     size_t attr_size);

struct irdmadv_cq_buf_attr {
	uint64_t comp_mask;
	uint64_t buf_size;
	uint64_t shadow_buf_size;
	uint64_t align;
};

int irdmadv_get_cq_buf_attr(struct ibv_context *context,
			    const struct ibv_cq_init_attr_ex *ibv_attr,
			    struct irdmadv_cq_buf_attr *buf_attr,
			    size_t buf_attr_size);

struct irdmadv_qp_buf_attr {
	uint64_t comp_mask;
	uint64_t buf_size;
	uint64_t align;
};

int irdmadv_get_qp_buf_attr(struct ibv_context *context,
			    const struct ibv_qp_init_attr *ibv_attr,
			    struct irdmadv_qp_buf_attr *buf_attr,
			    size_t buf_attr_size);

struct irdmadv_cq_init_attr {
	uint64_t comp_mask;
	struct ibv_buf *buf;
	struct ibv_buf *shadow_buf;
	uint64_t buf_offset;
	uint64_t shadow_buf_offset;
};

struct ibv_cq_ex *irdmadv_create_cq(
	struct ibv_context *context, const struct ibv_cq_init_attr_ex *ibv_attr,
	const struct irdmadv_cq_init_attr *irdma_attr, size_t irdma_attr_size);

struct irdmadv_qp_init_attr {
	uint64_t comp_mask;
	struct ibv_buf *buf;
	uint64_t buf_offset;
};

struct ibv_qp *irdmadv_create_qp(struct ibv_pd *pd,
				 struct ibv_qp_init_attr *ibv_attr,
				 const struct irdmadv_qp_init_attr *irdma_attr,
				 size_t irdma_attr_size);

#ifdef __cplusplus
}
#endif

#endif /* _IRDMA_DV_H_ */
