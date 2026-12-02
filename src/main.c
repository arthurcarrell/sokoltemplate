// sokol
#include "sokol_app.h"
#include "sokol_gfx.h"
#include "sokol_log.h"
#include "sokol_glue.h"

#include "shaders/triangle.glsl.h"

#include <stdio.h>

static struct {
    sg_pass_action pass_action;
    sg_pipeline pipeline;
    sg_bindings bind;
} state;

void init() {
    // setup sokol
    sg_setup(&(sg_desc) {
        .environment = sglue_environment(),
        .logger.func = slog_func
    });

    // create verticies for triangle
    float verticies[] = {
        // x, y, z,   r, g, b, a
        0.0f, 0.5f, 0.5f, 1.0f, 0.0f, 0.0f, 1.0f,
        0.5f, -0.5f, 0.5f, 0.0f, 1.0f, 0.0f, 1.0f,
        -0.5f, -0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 1.0f
    };

    // bind verticies
    state.bind.vertex_buffers[0] = sg_make_buffer(&(sg_buffer_desc){
        .data = SG_RANGE(verticies)
    });

    sg_shader shader = sg_make_shader(triangle_shader_desc(sg_query_backend()));

    state.pipeline = sg_make_pipeline(&(sg_pipeline_desc) {
        .layout = {
            .attrs = {
                [0] = { .format=SG_VERTEXFORMAT_FLOAT3 }, // x, y, z
                [1] = { .format=SG_VERTEXFORMAT_FLOAT4 } // r, g, b, a
            }
        },
        .shader = shader
    });
}

void frame() {
    sg_begin_pass(&(sg_pass){
        .action = state.pass_action,
        .swapchain = sglue_swapchain()
    });
    sg_apply_pipeline(state.pipeline);
    sg_apply_bindings(&state.bind);
    sg_draw(0, 3, 1);
    sg_end_pass();
    sg_commit();
}
void cleanup() {}
void event(const sapp_event *event) {}

sapp_desc sokol_main(int argc, char **argv) {
    return (sapp_desc) {
        .width = 640,
        .height = 480,
        .init_cb = init,
        .frame_cb = frame,
        .cleanup_cb = cleanup,
        .event_cb = event,
        .logger = slog_func
    };
}