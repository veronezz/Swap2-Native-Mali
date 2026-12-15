#ifndef VKA_UI_DIAG_H
#define VKA_UI_DIAG_H
/* Diagnostic only: infer likely UI from render state, not shader semantics. */
enum { UI_KEEP=0, UI_MESH, UI_NO_COLOR, UI_DEPTH, UI_DISCARD, UI_INDIRECT, UI_MRT, UI_COUNT, UI_KEEP_3D, UI_LARGE_3D, UI_UNKNOWN_3D, UI_REASON_N };
static inline int vka_ui_reason(int mode, int mesh, int colors, int depth_test,
                               int discard, int indirect, int count, int instances, int max_count) {
    if (mode != 1 && mode != 2) return UI_KEEP;
    if (mesh) return UI_MESH;
    if (discard) return UI_DISCARD;
    if (!colors) return UI_NO_COLOR;
    if (depth_test) return UI_DEPTH;
    if (mode == 2) {
        if (indirect) return UI_INDIRECT;
        if (colors > 1) return UI_MRT;
        if (count < 0 || count > max_count || instances > 1) return UI_COUNT;
    }
    return UI_KEEP;
}
/* Modes 3/4 restore conventional 3D draws on small attachments. The extent
 * is a conservative maximum of the base textures, not an allocation resize.
 * No-color depth passes are restored only in mode 4. A large depth attachment
 * is rejected even with depth test off, so it cannot bypass the guard. */
static inline int vka_ui_progressive(int mode, int mesh, int colors, int has_depth,
                                     int depth_test, int discard, unsigned max_extent,
                                     unsigned depth_extent, unsigned limit) {
    if (mesh) return UI_MESH;
    if (discard) return UI_DISCARD;
    if (has_depth) {
        if (!depth_extent || !max_extent) return UI_UNKNOWN_3D;
        if (max_extent > limit) return UI_LARGE_3D;
        if (!colors && mode == 3) return UI_NO_COLOR;
        return UI_KEEP_3D;
    }
    if (!colors) return UI_NO_COLOR;
    if (depth_test) return UI_DEPTH;
    return UI_KEEP;
}
#endif
