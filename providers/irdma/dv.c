// SPDX-License-Identifier: GPL-2.0 or Linux-OpenIB

#include <config.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>

#include "umain.h"
#include "irdmadv.h"

int irdmadv_query_device(struct ibv_context *context,
			 struct irdmadv_device_attr *attr, size_t attr_size)
{
	struct irdma_uvcontext *iwvctx;

	if (!is_irdma_dev(context->device))
		return EOPNOTSUPP;

	iwvctx = container_of(context, struct irdma_uvcontext, ibv_ctx.context);

	if (attr_size < offsetofend(typeof(*attr), hw_rev))
		return EINVAL;

	memset(attr, 0, attr_size);
	attr->hw_rev = iwvctx->uk_attrs.hw_rev;

	return 0;
}

int irdmadv_export_db_dmabuf_fd(struct ibv_context *context)
{
	struct irdma_uvcontext *iwvctx;

	if (!is_irdma_dev(context->device)) {
		errno = EOPNOTSUPP;
		return -1;
	}

	iwvctx = container_of(context, struct irdma_uvcontext, ibv_ctx.context);

	return ibv_cmd_export_dmabuf_fd(context, iwvctx->db_mmap_key);
}

int irdmadv_query_cq(struct ibv_cq *cq, struct irdmadv_cq_attr *attr,
		     size_t attr_size)
{
	struct irdma_ucq *iwucq;

	if (!is_irdma_dev(cq->context->device))
		return EOPNOTSUPP;

	iwucq = container_of(cq, struct irdma_ucq, verbs_cq.cq);

	if (attr_size < offsetofend(typeof(*attr), cq_id))
		return EINVAL;

	memset(attr, 0, attr_size);
	attr->buf = iwucq->cq.cq_base;
	attr->shadow_area = (__force uint64_t *)iwucq->cq.shadow_area;
	attr->arm_db = iwucq->cq.cqe_alloc_db;
	attr->entry_size = iwucq->cq.avoid_mem_cflct ?
				   sizeof(struct irdma_extended_cqe) :
				   sizeof(struct irdma_cqe);
	attr->num_entries = iwucq->cq.cq_ring.size;
	attr->cq_id = iwucq->cq.cq_id;

	return 0;
}

int irdmadv_query_qp(struct ibv_qp *qp, struct irdmadv_qp_attr *attr,
		     size_t attr_size)
{
	struct irdma_uqp *iwuqp;

	if (!is_irdma_dev(qp->context->device))
		return EOPNOTSUPP;

	iwuqp = container_of(qp, struct irdma_uqp, verbs_qp.qp);

	if (attr_size < offsetofend(typeof(*attr), rq_num_entries))
		return EINVAL;

	memset(attr, 0, attr_size);
	attr->sq_buf = iwuqp->qp.sq_base;
	attr->shadow_area = (__force uint64_t *)iwuqp->qp.shadow_area;
	attr->sq_db = iwuqp->qp.wqe_alloc_db;
	attr->sq_quantum_size = IRDMA_QP_WQE_MIN_SIZE;
	attr->sq_num_quanta = iwuqp->qp.sq_ring.size;
	attr->sq_head = IRDMA_RING_CURRENT_HEAD(iwuqp->qp.sq_ring);
	if (!iwuqp->qp.srq_uk) {
		attr->rq_buf = iwuqp->qp.rq_base;
		attr->rq_entry_size = iwuqp->qp.rq_wqe_size_multiplier *
				      IRDMA_QP_WQE_MIN_SIZE;
		attr->rq_num_entries = iwuqp->qp.rq_ring.size;
	}

	return 0;
}

int irdmadv_get_cq_buf_attr(struct ibv_context *context,
			    const struct ibv_cq_init_attr_ex *ibv_attr,
			    struct irdmadv_cq_buf_attr *buf_attr,
			    size_t buf_attr_size)
{
	struct irdma_uvcontext *iwvctx;
	size_t buf_size, shadow_buf_size;
	int ret;

	if (!is_irdma_dev(context->device))
		return EOPNOTSUPP;

	if (buf_attr_size < offsetofend(typeof(*buf_attr), align))
		return EINVAL;

	iwvctx = container_of(context, struct irdma_uvcontext, ibv_ctx.context);
	ret = irdma_get_cq_umem_sizes(iwvctx, ibv_attr, &buf_size,
				      &shadow_buf_size);
	if (ret)
		return ret;

	memset(buf_attr, 0, buf_attr_size);
	buf_attr->buf_size = buf_size;
	buf_attr->shadow_buf_size = shadow_buf_size;
	buf_attr->align = sysconf(_SC_PAGESIZE);

	return 0;
}

int irdmadv_get_qp_buf_attr(struct ibv_context *context,
			    const struct ibv_qp_init_attr *ibv_attr,
			    struct irdmadv_qp_buf_attr *buf_attr,
			    size_t buf_attr_size)
{
	struct irdma_uvcontext *iwvctx;
	size_t buf_size;
	int ret;

	if (!is_irdma_dev(context->device))
		return EOPNOTSUPP;

	if (buf_attr_size < offsetofend(typeof(*buf_attr), align))
		return EINVAL;

	iwvctx = container_of(context, struct irdma_uvcontext, ibv_ctx.context);
	ret = irdma_get_qp_umem_size(iwvctx, ibv_attr, &buf_size);
	if (ret)
		return ret;

	memset(buf_attr, 0, buf_attr_size);
	buf_attr->buf_size = buf_size;
	buf_attr->align = sysconf(_SC_PAGESIZE);

	return 0;
}
