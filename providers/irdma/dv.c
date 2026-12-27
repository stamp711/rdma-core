// SPDX-License-Identifier: GPL-2.0 or Linux-OpenIB

#include <config.h>
#include <errno.h>

#include "umain.h"
#include "irdmadv.h"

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
