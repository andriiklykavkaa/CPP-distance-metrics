#version 330 core
out vec4 FragColor;

uniform vec2 points[100];
uniform vec3 colors[100];
uniform int numPoints;
uniform vec2 resolution;

float manhattanDistance(vec2 p1, vec2 p2) {
    return abs(p1.x - p2.x) + abs(p1.y - p2.y);
}

void main()
{
    vec2 st = gl_FragCoord.xy / resolution.xy;
    
    float minDist = 2.0;
    int closestIndex = 0;

    for (int i = 0; i < numPoints; i++) {
        float dist = manhattanDistance(st, points[i]);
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
