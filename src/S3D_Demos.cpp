class Demo
{
public:
	virtual void Load(S3D_Renderer* renderer) {}
	virtual void Unload(S3D_Renderer* renderer) {}

	virtual void Update(S3D_Renderer* renderer) {}
	virtual void Draw(S3D_Renderer* renderer) {}
};

// Screen-space gradient
class Demo1 : public Demo
{
public:
	void Update(S3D_Renderer* renderer) final
	{
		float t = sinf(GetTime()) * 0.5f + 0.5f;
		//Color color = WHITE;
		//color.g++; // "Overflow"  -- wraps from highest (255) to lowest (0)
		//color.g--; // "Underflow" -- wraps from lowest (0) to 255 (highest)
		// If you pass a value less than 0.0 or greater than 1.0 to ColorFromNormalized, expect problems!
		for (int x = 0; x < renderer->width; x++)
		{
			for (int y = 0; y < renderer->height; y++)
			{
				float u = x / (float)(renderer->width  - 1);
				float v = y / (float)(renderer->height - 1);
				Color color = ColorFromNormalized({ u, v, t, 1.0f });
				S3D_SetPixelColor(renderer->color_buffer, x, y, color);
			}
		}
	}
};

// NDC circle
class Demo2 : public Demo
{
public:
	void Update(S3D_Renderer* renderer) final
	{
		for (int x = 0; x < renderer->width; x++)
		{
			for (int y = 0; y < renderer->height; y++)
			{
				float u = x / (float)(renderer->width - 1);
				float v = y / (float)(renderer->height - 1);
				Vector3 ndc = S3D_ScreenToNDC(renderer, { x, y }); // [-1..1]

				// Visualize how S3D_ScreenToNDC transforms uvs to screen centre
				//ndc = Vector3Clamp(ndc, Vector3Zeros, Vector3Ones);
				//Color color = ColorFromNormalized({ ndc.x, ndc.y, 0.0f, 1.0f });

				// ColorFromNormalized will overflow unless we clamp!
				float d = Vector3Length(ndc);
				d = fminf(d, 1.0f);
				Color color = ColorFromNormalized({ d, d, d, 1.0f });
				S3D_SetPixelColor(renderer->color_buffer, x, y, color);
			}
		}
	}
};

// Lab 3
class Demo3 : public Demo
{
public:
	void Update(S3D_Renderer* renderer) final
	{
		S3D_ClearColor(renderer, BLACK);

		S3D_Rectangle rec{};
		rec.min.x = renderer->width * 0.4f;
		rec.min.y = renderer->height * 0.4f;
		rec.max.x = renderer->width * 0.6f;
		rec.max.y = renderer->height * 0.6f;

		S3D_DrawLineX(renderer, 100, 0, renderer->width - 1, RED);
		S3D_DrawLineY(renderer, 100, 0, renderer->height - 1, GREEN);
		S3D_DrawRectangle(renderer, rec, BLUE);
		S3D_DrawRectangleLines(renderer, rec, MAGENTA);

		Vector2i mouse = S3D_GetMousePosition(renderer);
		S3D_DrawLine(renderer, renderer->width / 2, renderer->height / 2, mouse.x, mouse.y, MAROON, PURPLE);

		int radius = 5;
		if (S3D_CheckScreenContainsCircle(renderer, mouse.x, mouse.y, radius))
		{
			S3D_DrawCircle(renderer, mouse.x, mouse.y, 5, VIOLET);
		}
	}
};

class Demo4 : public Demo
{
public:
	
	void Load(S3D_Renderer* renderer) final
	{
		triangle_vertices.resize(3);
		triangle_vertices[0] = {  0.0f, 0.5f, 0.0f };
		triangle_vertices[1] = { -0.5f, -0.5f, 0.0f };
		triangle_vertices[2] = {  0.5f, -0.5f, 0.0f };

		plane_vertices.resize(4);
		plane_vertices[0] = {  0.75f,  0.75f, 0.0f };	// top-right
		plane_vertices[1] = { -0.75f,  0.75f, 0.0f };	// top-left
		plane_vertices[2] = { -0.75f, -0.75f, 0.0f };	// bottom-left
		plane_vertices[3] = {  0.75f, -0.75f, 0.0f };	// bottom-right

		plane_indices.resize(6);
		plane_indices[0] = 0;
		plane_indices[1] = 1;
		plane_indices[2] = 2;
		plane_indices[3] = 0;
		plane_indices[4] = 2;
		plane_indices[5] = 3;

		S3D_LoadMeshSphere(&sphere);
	}

	void Unload(S3D_Renderer* renderer) final
	{
		triangle_vertices.clear();
		plane_vertices.clear();
		S3D_LoadMeshSphere(&sphere);
	}

	void Update(S3D_Renderer* renderer) final
	{
		S3D_ClearColor(renderer, BLACK);

		Matrix rotation = MatrixScale(0.25f, 0.25f, 0.25f) * MatrixRotateZ(100.0f * DEG2RAD * GetTime()) * MatrixRotateY(10.0f * DEG2RAD * GetTime());
		for (size_t i = 0; i < sphere.indices.size(); i += 3)
		{
			uint16_t index0 = sphere.indices[i + 0];
			uint16_t index1 = sphere.indices[i + 1];
			uint16_t index2 = sphere.indices[i + 2];

			Vector3 ndc0 = sphere.positions[index0];
			Vector3 ndc1 = sphere.positions[index1];
			Vector3 ndc2 = sphere.positions[index2];

			ndc0 *= rotation;
			ndc1 *= rotation;
			ndc2 *= rotation;

			S3D_DrawTriangleWireframes(renderer, ndc0, ndc1, ndc2, RED);
		}
	}

private:
	std::vector<Vector3> triangle_vertices;
	std::vector<Vector3> plane_vertices;
	std::vector<uint16_t> plane_indices;
	S3D_Mesh sphere;
};

class Demo5 : public Demo
{
public:

	void Load(S3D_Renderer* renderer) final
	{
		S3D_LoadMeshPlane(&plane);
		S3D_LoadMeshSphere(&sphere);
		S3D_LoadMeshObj(&head, "./assets/meshes/head.obj");

		S3D_CameraLookAt(&camera, { 75.0f, 60.0f, 45.0f }, Vector3Zeros, Vector3UnitY);
		S3D_CameraPerspective(&camera, 90.0f, renderer->width / (float)renderer->height, 0.01f, 1000.0f);
	}

	void Unload(S3D_Renderer* renderer) final
	{
		S3D_UnloadMesh(&plane);
		S3D_UnloadMesh(&sphere);
		S3D_UnloadMesh(&head);
	}

	void Update(S3D_Renderer* renderer) final
	{
		S3D_ClearColor(renderer, BLACK);
		S3D_CameraUpdate(&camera, 50.0f, 50.0f);

		Matrix view = S3D_CameraViewMatrix(camera);
		Matrix proj = S3D_CameraProjMatrix(camera);
		float time = GetTime();

		{
			float sun_radius = 5.0f;
			Matrix world = MatrixScale(sun_radius, sun_radius, sun_radius);
			Matrix mvp = world * view * proj;
			S3D_DrawMeshWireframes(renderer, head, mvp, ORANGE);
		}
		
		{
			float mercury_radius = 0.5f;
			float rotation_speed = 1.0f / 117.0f;
			float orbit_speed = 1.0f / 0.5f;
			Vector3 translation = Vector3UnitX * 10.0f;
			Color color = RED;

			Matrix scale = MatrixScale(mercury_radius, mercury_radius, mercury_radius);
			Matrix self_rotation = MatrixRotateZ(rotation_speed * time);
			Matrix orbit_radius = MatrixTranslate(translation.x, translation.y, translation.z);
			Matrix orbit_rotation = MatrixRotateY(orbit_speed * time);
			Matrix world = scale * self_rotation * orbit_radius * orbit_rotation;
			Matrix mvp = world * view * proj;
			S3D_DrawMeshWireframes(renderer, sphere, mvp, color);
		}
	}

private:
	S3D_Mesh plane;
	S3D_Mesh sphere;
	S3D_Mesh head;
	S3D_Camera camera;
};

Vector3 ShadeBarycentric(S3D_Fragment fragment, const S3D_UniformData& uniform)
{
	Vector3 color = fragment.bc;
	return color;
}

// Phong shading with ambient, diffuse, and specular lighting (Used Shadertoy as a reference and autocomplete help finished the rest of the code.)
Vector3 ShadePhong(S3D_Fragment fragment, const S3D_UniformData& uniform)
{
	Vector3 n = Vector3Normalize(fragment.n);
	Vector3 to_light = uniform.light_position - fragment.p;
	float distance_to_light = Vector3Length(to_light);
	Vector3 l = distance_to_light > 0.0f ? to_light / distance_to_light : Vector3Zeros;
	Vector3 v = Vector3Normalize(uniform.camera_position - fragment.p);

	float diffuse = fmaxf(Vector3DotProduct(n, l), 0.0f);
	float attenuation = uniform.radius > 0.0f
		? fmaxf(1.0f - distance_to_light / uniform.radius, 0.0f)
		: 1.0f;

	Vector3 reflection = Vector3Reflect(l * -1.0f, n);
	float specular = powf(fmaxf(Vector3DotProduct(reflection, v), 0.0f), 32.0f);
	float intensity = uniform.ambient_intensity
		+ attenuation * (uniform.diffuse_intensity * diffuse + uniform.specular_intensity * specular);

	return uniform.light_color * intensity;
}

Vector3 ShadePositions(S3D_Fragment fragment, const S3D_UniformData& uniform)
{
	Vector3 color = fragment.p;
	return color;
}

Vector3 ShadeNormals(S3D_Fragment fragment, const S3D_UniformData& uniform)
{
	Vector3 color = fragment.n;
	return color;
}

Vector3 ShadeTcoords(S3D_Fragment fragment, const S3D_UniformData& uniform)
{
	Vector3 color = { fragment.t.x, fragment.t.y, 0.0 };
	return color;
}

Vector3 ShadeTexture(S3D_Fragment fragment, const S3D_UniformData& uniform)
{
	Vector3 color = S3D_SampleImage(uniform.image, fragment.t.x, fragment.t.y);
	return color;
}

Vector3 ShadeLighting(S3D_Fragment fragment, const S3D_UniformData& uniform)
{
	// ***YOU NEED WAY MORE THAN THIS TO RECEIVE MARKS FOR LIGHTING IN ASSIGNMENT 2***
	Vector3 L = Vector3Normalize(uniform.light_position - fragment.p);
	float dotNL = fmaxf(Vector3DotProduct(fragment.n, L), 0.0f);

	Vector3 color = uniform.light_color * dotNL;
	return color;
}

Vector3 ShadeCustom(S3D_Fragment fragment, const S3D_UniformData& uniform)
{
	Vector3 L = Vector3Normalize(uniform.light_position - fragment.p);
	float dotNL = fmaxf(Vector3DotProduct(fragment.n, L), 0.0f);

	Vector3 light_color = uniform.light_color * dotNL;
	Vector3 texture_color = S3D_SampleImage(uniform.image, fragment.t.x, fragment.t.y);

	// Stay in drugs kids, don't do school (acid-trip shader)!
	Vector3 color = light_color * texture_color + uniform.light_color * 0.25f;
	return color;
}

Vector3 ShadeFlatColor(S3D_Fragment fragment, const S3D_UniformData& uniform)
{
	return uniform.light_color;
}


class Demo6 : public Demo
{
public:
	void Load(S3D_Renderer* renderer) final
	{
		S3D_LoadMeshObj(&mesh, "./assets/meshes/head.obj");
		image = LoadImage("./assets/textures/head.png");
		assert(image.format == RL_PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
		ImageFlipVertical(&image);

		S3D_CameraLookAt(&camera, { 0.0f, 0.0f, 10.0f }, Vector3Zeros, Vector3UnitY);
		S3D_CameraPerspective(&camera, 90.0f, renderer->width / (float)renderer->height, 0.01f, 1000.0f);
	}

	void Unload(S3D_Renderer* renderer) final
	{
		UnloadImage(image);
		S3D_UnloadMesh(&mesh);
	}

	void Update(S3D_Renderer* renderer) final
	{
		static size_t shader_index = 4;
		if (IsKeyPressed(KEY_TAB))
			++shader_index %= shaders.size();
		S3D_FragmentShader shader = shaders[shader_index];

		S3D_ClearColor(renderer, WHITE);
		S3D_ClearDepth(renderer, 1.0f);
		S3D_CameraUpdate(&camera, 50.0f, 50.0f);

		float time = GetTime();
		Matrix view = S3D_CameraViewMatrix(camera);
		Matrix proj = S3D_CameraProjMatrix(camera);
		Matrix world = MatrixIdentity();
		Matrix mvp = world * view * proj;

		S3D_UniformData uniform{};
		uniform.world = world;
		uniform.normal = MatrixTranspose(MatrixInvert(Matrix3x3(world)));
		uniform.mvp = mvp;
		uniform.image = image;
		uniform.light_color = RainbowFade(time * 0.1f);//Vector3Ones;
		uniform.light_position = Vector3{ 0.0f, 5.0f, 5.0f } * MatrixRotateZ(100.0f * DEG2RAD * time);
		S3D_DrawMesh(renderer, mesh, uniform, shader);
	}

private:
	Image image;
	S3D_Mesh mesh;
	S3D_Camera camera;
	std::array<S3D_FragmentShader, 7> shaders
	{
		ShadeBarycentric,
		ShadePositions,
		ShadeNormals,
		ShadeTcoords,
		ShadeTexture,
		ShadeLighting,
		ShadeCustom
	};

	Vector3 Palette(float t, Vector3 a, Vector3 b, Vector3 c, Vector3 d)
	{
		//a + b * cosf(6.283185f * (c * t + d));
		Vector3 n{};
		n.x = cosf(6.283185f * (c.x * t + d.x));
		n.y = cosf(6.283185f * (c.y * t + d.y));
		n.z = cosf(6.283185f * (c.z * t + d.z));
		return a + b * n;
	}

	Vector3 RainbowFade(float t)
	{
		Vector3 a = { 0.500, 0.500, 0.500 };
		Vector3 b = { 0.500, 0.500, 0.500 };
		Vector3 c = { 3.138, 3.138, 3.138 };
		Vector3 d = { 1.000, 0.333, 0.667 };
		return Palette(t, a, b, c, d);
	}
};

class Demo7 : public Demo
{
public:
	void Load(S3D_Renderer* renderer) final
	{
		S3D_LoadMeshSphere(&sphere);
		S3D_CameraLookAt(&camera, { 0.0f, 0.0f, 10.0f }, Vector3Zeros, Vector3UnitY);
		S3D_CameraPerspective(&camera, 90.0f, renderer->width / (float)renderer->height, 0.01f, 1000.0f);
	}

	void Unload(S3D_Renderer* renderer) final
	{
		S3D_UnloadMesh(&sphere);
	}

	void Update(S3D_Renderer* renderer) final
	{
		S3D_ClearColor(renderer, BLACK);
		S3D_ClearDepth(renderer, 1.0f);

		Matrix view = S3D_CameraViewMatrix(camera);
		Matrix proj = S3D_CameraProjMatrix(camera);
		float time = fmodf((float)GetTime(), 3.0f); // Timer of 3 seconds, for a 3-second loop
		float rotate = time / 3.0f; // Normalized timer from 0 to 1 for a 3-second loop
		float angle = rotate * 5.0f * PI; // 5 rotations in 3 seconds
		float radius = 8.0f * (1.0f - rotate); // The radius shrinks from 8.0 to 0.0 over 3 seconds 
		Vector3 pos = { cosf(angle) * radius, sinf(angle) * radius, 3.0f }; // allows the sphere to rotate into origin
		Matrix world = MatrixScale(1.0f, 1.0f, 1.0f) + MatrixTranslate(pos.x, pos.y, pos.z); // scale and translate the sphere to the correct position

		// Uniform data for the fragment shader (copied from Demo6)
		S3D_UniformData uniform{};
		uniform.world = world;
		uniform.normal = MatrixTranspose(MatrixInvert(Matrix3x3(world)));
		uniform.mvp = world * view * proj;

		S3D_DrawMesh(renderer, sphere, uniform, ShadeBarycentric);
	}

private:
	Image image;
	S3D_Mesh mesh;
	S3D_Mesh sphere;
	S3D_Camera camera;
	std::array<S3D_FragmentShader, 7> shaders
	{
		ShadeBarycentric,
		ShadePositions,
		ShadeNormals,
		ShadeTcoords,
		ShadeTexture,
		ShadeLighting,
		ShadeCustom
	};

	Vector3 Palette(float t, Vector3 a, Vector3 b, Vector3 c, Vector3 d)
	{
		//a + b * cosf(6.283185f * (c * t + d));
		Vector3 n{};
		n.x = cosf(6.283185f * (c.x * t + d.x));
		n.y = cosf(6.283185f * (c.y * t + d.y));
		n.z = cosf(6.283185f * (c.z * t + d.z));
		return a + b * n;
	}

	Vector3 RainbowFade(float t)
	{
		Vector3 a = { 0.500, 0.500, 0.500 };
		Vector3 b = { 0.500, 0.500, 0.500 };
		Vector3 c = { 3.138, 3.138, 3.138 };
		Vector3 d = { 1.000, 0.333, 0.667 };
		return Palette(t, a, b, c, d);
	}
};

class Demo8 : public Demo
{
public:
	void Load(S3D_Renderer* renderer) final
	{
		S3D_LoadMeshObj(&mesh, "./assets/meshes/head.obj");

		S3D_CameraLookAt(&camera, { 0.0f, 0.0f, 5.0f }, Vector3Zeros, Vector3UnitY);
		S3D_CameraPerspective(&camera, 90.0f, renderer->width / (float)renderer->height, 0.01f, 1000.0f);
	}

	void Unload(S3D_Renderer* renderer) final
	{
		S3D_UnloadMesh(&mesh);
	}

	void Update(S3D_Renderer* renderer) final
	{
		S3D_ClearColor(renderer, BLACK);
		S3D_ClearDepth(renderer, 1.0f);

		Matrix view = S3D_CameraViewMatrix(camera);
		Matrix proj = S3D_CameraProjMatrix(camera);

		Matrix world = MatrixTranslate(0.0f, 0.0f, 0.0f) * MatrixScale(1.0f, 1.0f, 1.0f);
		Matrix mvp = world * view * proj;

		float time = (float)(GetTime());
		S3D_UniformData uniform{};
		uniform.world = world;
		uniform.normal = MatrixTranspose(MatrixInvert(Matrix3x3(world)));
		uniform.mvp = mvp;
		uniform.light_position = { 0.0f, sinf(time) * 10.0f, 5.0f };
		uniform.light_color = Vector3Ones;
		uniform.camera_position = camera.position;
		uniform.ambient_intensity = 0.25f;
		uniform.diffuse_intensity = 0.75f;
		uniform.specular_intensity = 1.0f;
		uniform.radius = 10.0f;

		S3D_DrawMesh(renderer, mesh, uniform, ShadePhong);
	}

private:
	S3D_Mesh mesh;
	S3D_Camera camera;
	std::array<S3D_FragmentShader, 7> shaders
	{
		ShadeBarycentric,
		ShadePositions,
		ShadeNormals,
		ShadeTcoords,
		ShadeTexture,
		ShadeLighting,
		ShadeCustom
	};

	Vector3 Palette(float t, Vector3 a, Vector3 b, Vector3 c, Vector3 d)
	{
		//a + b * cosf(6.283185f * (c * t + d));
		Vector3 n{};
		n.x = cosf(6.283185f * (c.x * t + d.x));
		n.y = cosf(6.283185f * (c.y * t + d.y));
		n.z = cosf(6.283185f * (c.z * t + d.z));
		return a + b * n;
	}

	Vector3 RainbowFade(float t)
	{
		Vector3 a = { 0.500, 0.500, 0.500 };
		Vector3 b = { 0.500, 0.500, 0.500 };
		Vector3 c = { 3.138, 3.138, 3.138 };
		Vector3 d = { 1.000, 0.333, 0.667 };
		return Palette(t, a, b, c, d);
	}
};

class Demo9 : public Demo
{
public:
	void Load(S3D_Renderer* renderer) final
	{
		S3D_LoadMeshSphere(&sphere);
		S3D_CameraLookAt(&camera, { 0.0f, 0.0f, 8.0f }, Vector3Zeros, Vector3UnitY);
		S3D_CameraPerspective(&camera, 60.0f, renderer->width / (float)renderer->height, 0.01f, 1000.0f);
	}

	void Unload(S3D_Renderer* renderer) final
	{
		S3D_UnloadMesh(&sphere);
	}

	void Update(S3D_Renderer* renderer) final
	{
		S3D_ClearColor(renderer, BLACK);
		S3D_ClearDepth(renderer, 1.0f);

		Matrix view = S3D_CameraViewMatrix(camera);
		Matrix proj = S3D_CameraProjMatrix(camera);
		float time = (float)GetTime();
		float radius = 2.0f;

		for (int i = 0; i < 6; i++)
		{
			float spinrotation = time * 0.9f + i * PI * 0.6f;
			Vector3 pos ={ cosf(spinrotation) * radius, sinf(spinrotation) * radius, 0.0f};

			Matrix scale = MatrixScale(0.3f, 0.3f, 0.3f);
			Matrix rotation = MatrixRotateY(time * 1.4f + i);
			Matrix orbit = MatrixTranslate(pos.x, pos.y, pos.z);
			Matrix world = scale * rotation * orbit;

			S3D_UniformData uniform{};
			uniform.world = world;
			uniform.normal = MatrixTranspose(MatrixInvert(Matrix3x3(world)));
			uniform.mvp = world * view * proj;
			float c_time = time * 0.8f + i * 0.7f;
			uniform.light_color = { sinf(c_time) * 0.5f + 0.5f, sinf(c_time + 2.094f) * 0.5f + 0.5f, sinf(c_time + 4.188f) * 0.5f + 0.5f };

			S3D_DrawMesh(renderer, sphere, uniform, ShadeFlatColor);
		}
	}

private:
	S3D_Mesh sphere;
	S3D_Camera camera;

};