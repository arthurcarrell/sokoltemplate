@vs vs
in vec4 pos;
in vec4 col;
out vec4 color;

void main() {
    gl_Position = pos;
    color = col;
}

@end
@fs fs
in vec4 color;
out vec4 frag_col;

void main() {
    frag_col = color;
}
@end

@program triangle vs fs