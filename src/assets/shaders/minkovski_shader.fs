#version 330 core
out vec4 FragColor;

uniform vec2 points[100];
uniform vec3 colors[100];
uniform int numPoints;
uniform vec2 resolution;

float minkowskiDistance(vec2 p1, vec2 p2) {
    float p = 10.0;
    float dx = abs(p1.x - p2.x);
    float dy = abs(p1.y - p2.y);
    return pow(pow(dx, p) + pow(dy, p), 1.0 / p);
}

void main()
{
    vec2 st = gl_FragCoord.xy / resolution.xy;
    
    float minDist = 2.0;
    int closestIndex = 0;

    for (int i = 0; i < numPoints; i++) {
        float dist = minkowskiDistance(st, points[i]);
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
