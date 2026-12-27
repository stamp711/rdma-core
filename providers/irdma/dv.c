// SPDX-License-Identifier: GPL-2.0 or Linux-OpenIB

#include <config.h>
#include <errno.h>
#include <string.h>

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
