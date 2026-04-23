#version 330 core
out vec4 FragColor;

uniform vec2 points[100];
uniform vec3 colors[100];
uniform int numPoints;
uniform vec2 resolution;

void main()
{
    vec2 st = gl_FragCoord.xy / resolution.xy;
    
    float minDist = 2.0;
    int closestIndex = 0;

    for (int i = 0; i < numPoints; i++) {
        float dist = distance(st, points[i]);
        if (dist < minDist) {
            minDist = dist;
            closestIndex = i;
        }
    }

    vec3 color = colors[closestIndex];
    
    if (minDist < 0.005) {
        color *= 0.5;
    }

    FragColor = vec4(color, 1.0);
}
