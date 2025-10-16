#version 300 es

#ifdef GL_FRAGMENT_PRECISION_HIGH
precision mediump float;
#endif

out vec4 FragColor;

void main()
{
    FragColor = vec4(1.0); // set alle 4 vector values to 1.0
}