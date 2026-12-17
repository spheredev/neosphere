/**
 *  Sphere: the JavaScript game platform
 *  Copyright (c) 2015-2027, Where'd She Go?
 *  All rights reserved.
 *
 *  Redistribution and use in source and binary forms, with or without
 *  modification, are permitted provided that the following conditions are met:
 *
 *  * Redistributions of source code must retain the above copyright notice,
 *    this list of conditions and the following disclaimer.
 *
 *  * Redistributions in binary form must reproduce the above copyright notice,
 *    this list of conditions and the following disclaimer in the documentation
 *    and/or other materials provided with the distribution.
 *
 *  * Neither the name of Spherical nor the names of its contributors may be
 *    used to endorse or promote products derived from this software without
 *    specific prior written permission.
 *
 *  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 *  AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 *  IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 *  ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
 *  LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 *  CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 *  SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 *  INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 *  CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 *  ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 *  POSSIBILITY OF SUCH DAMAGE.
**/

#include "neosphere.h"
#include "ai.h"

#include "geometry.h"

struct net
{
	double* grid;
	size_t  num_arcs;
};

struct ai
{
	unsigned int refcount;
	unsigned int id;
	double*      sartis;
	double*      martis;
};

static unsigned int s_next_ai_id = 1;

ai_t*
ai_new(int size, ai_type_t type)
{
	ai_t* ai;

	int i;

	console_log(1, "creating AI circuit #%u with %'d neurons", s_next_ai_id, size);
	if (!(ai = calloc(1, sizeof(ai_t))))
		goto on_error;
	ai->id = s_next_ai_id++;
	ai->sartis = malloc(size * sizeof(double));
	ai->martis = malloc(size * sizeof(double));
	for (i = 0; i < size; ++i) {
		ai->sartis[i] = NAN;
		ai->martis[i] = -1.0;
	}
	return ai_ref(ai);

on_error:
	return NULL;
}

ai_t*
ai_ref(ai_t* it)
{
	++it->refcount;
	return it;
}

void
ai_unref(ai_t* it)
{
	if (it == NULL || --it->refcount > 0)
		return;

	console_log(3, "disposing AI circuit #%u no longer in use", it->id);
	free(it->sartis);
	free(it->martis);
	free(it);
}

void
ai_update(ai_t* it)
{
	int x, y;
}
