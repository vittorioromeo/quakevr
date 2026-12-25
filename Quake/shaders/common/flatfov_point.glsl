vec3 FlatFovPoint(vec3 p, vec3 eye, vec3 axis, vec3 numbers) // numbers: scale, near, far
{
	vec3 d = p - eye;
	vec3 along = axis * dot(d, axis);
	return eye + along + (d - along) * mix(numbers.x, 1.0, smoothstep(numbers.y, numbers.z, length(d)));
}
