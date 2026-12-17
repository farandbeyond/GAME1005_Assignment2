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

// Lab 3 (pre-Thursday the 19th at 8am)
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

		// Functions you need to implement and test:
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
	std::vector<Vector3> triangle_vertices;
	std::vector<Vector3> plane_vertices;
	std::vector<uint16_t> plane_indices;

	S3D_Mesh sphere;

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

	void Update(S3D_Renderer* renderer) final
	{
		S3D_ClearColor(renderer, BLACK);
		//S3D_DrawTriangleWireframes(renderer, triangle_vertices[0], triangle_vertices[1], triangle_vertices[2], RED);

		// Pattern is the same whether we're sampling a plane's indices or a sphere's indices!
		//for (size_t i = 0; i < plane_indices.size(); i += 3)
		//{
		//	uint16_t index0 = plane_indices[i + 0];
		//	uint16_t index1 = plane_indices[i + 1];
		//	uint16_t index2 = plane_indices[i + 2];
		//
		//	Vector3 ndc0 = plane_vertices[index0];
		//	Vector3 ndc1 = plane_vertices[index1];
		//	Vector3 ndc2 = plane_vertices[index2];
		//
		//	S3D_DrawTriangleWireframes(renderer, ndc0, ndc1, ndc2, RED);
		//}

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
};

class Demo5 : public Demo
{
public:

	S3D_Mesh plane;
	S3D_Mesh sphere;
	S3D_Mesh head;
	S3D_Camera camera;

	void Load(S3D_Renderer* renderer) final
	{
		S3D_LoadMeshPlane(&plane);
		S3D_LoadMeshSphere(&sphere);
		S3D_LoadMeshObj(&head, "./assets/meshes/head.obj");

		S3D_CameraLookAt(&camera, { 75.0f, 60.0f, 45.0f }, Vector3Zeros, Vector3UnitY);
		S3D_CameraPerspective(&camera, 90.0f, renderer->width / (float)renderer->height, 0.01f, 1000.0f);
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

		// Optional challenges NOT required for Lab 4:
		// 1. Automate planet drawing by looping through an array of planets and constructing their transformation matrices
		// 2. Give each planet some moons!!!
	}
};

Vector3 Shader_Positions(S3D_Fragment fragment, const S3D_UniformData& uniform) {
	Vector3 color = fragment.p;
	return color;
}

Vector3 Shader_Barycentric(S3D_Fragment fragment, const S3D_UniformData& uniform) {
	Vector3 color = fragment.bc;
	return color;
}

Vector3 Shader_Normals(S3D_Fragment fragment, const S3D_UniformData& uniform) {
	Vector3 color = fragment.n;
	return color;
}

Vector3 Shader_TCoords(S3D_Fragment fragment, const S3D_UniformData& uniform) {
	Vector3 color = {fragment.t.x, fragment.t.y, 0.0};
	return color;
}

Vector3 Shader_Texture(S3D_Fragment fragment, const S3D_UniformData& uniform) {
	int x = fragment.t.x * (uniform.image.width - 1);
	int y = fragment.t.y * (uniform.image.height - 1);
	
	Vector4 color = ColorNormalize(S3D_GetPixelColor(uniform.image, x, y));

	return { color.x, color.y, color.z };
}

Vector3 Shader_Lighting(S3D_Fragment fragment, const S3D_UniformData& uniform) {

	Vector3 L = Vector3Normalize(uniform.light.position - fragment.p);
	float dotNL = fmaxf(Vector3DotProduct(fragment.n, L), 0.0);

	Vector3 color = uniform.light.color * dotNL;
	return color;
}

Vector3 Shader_LitTexture(S3D_Fragment fragment, const S3D_UniformData& uniform) {
	int x = fragment.t.x * (uniform.image.width - 1);
	int y = fragment.t.y * (uniform.image.height - 1);

	Vector4 texColor = ColorNormalize(S3D_GetPixelColor(uniform.image, x, y));

	Vector3 L = Vector3Normalize(uniform.light.position - fragment.p);
	float dotNL = fmaxf(Vector3DotProduct(fragment.n, L), 0.0);

	Vector3 lightColor = uniform.light.color * dotNL;

	Vector3 color = lightColor * Vector3{texColor.x, texColor.y, texColor.z};
	return color;
}

Vector3 Shader_Phong(S3D_Fragment fragment, const S3D_UniformData& uniform) {
	Vector3 L = Vector3Normalize(uniform.light.position - fragment.p);
	Vector3 V = Vector3Normalize(uniform.cameraPosition - fragment.p);
	//GLSL evaluates reflect(I, N) as I - 2.0 * dot(N, I) * N
	//Vector3 R = reflect(-L, N);
	//I: Incoming direction vector (often from camera to hit point, or from light toward surface—keep your sign convention consistent).
	//N : Unit - length surface normal(normalize(N)).
	//copied from the GoogleAI for transparency
	//Vector3 rayDir = Vector3Normalize(fragment.p - uniform.cameraPosition); // incoming ray direction
	//reflect(rayDir, fragment.n)
	//Vector3 R = rayDir - 2.0 * Vector3DotProduct(fragment.n, rayDir) * fragment.n;

	//is this right?
	Vector3 R = L - 2.0 * Vector3DotProduct(fragment.n, L) * fragment.n;
	float dotNL = fmaxf(Vector3DotProduct(fragment.n, L), 0.0);
	float dotVR = fmaxf(Vector3DotProduct(V, R), 0.0);

	Vector3 lightOutput = Vector3(0.0);
	lightOutput += uniform.light.color * uniform.light.ambient;
	lightOutput += uniform.light.color * uniform.light.diffuse * dotNL;
	lightOutput += uniform.light.color * uniform.light.specular * pow(dotVR, uniform.light.specular_power);
	return lightOutput;
}

Vector3 Shader_DirectionLight(S3D_Fragment fragment, const S3D_UniformData& uniform)
{
	Vector3 L = Vector3Normalize(-1 * uniform.light.direction - fragment.p);
	Vector3 V = Vector3Normalize(uniform.cameraPosition - Vector3{0.0, 0.0, 0.0});
	//GLSL evaluates reflect(I, N) as I - 2.0 * dot(N, I) * N
	//Vector3 R = reflect(-L, N);
	//I: Incoming direction vector (often from camera to hit point, or from light toward surface—keep your sign convention consistent).
	//N : Unit - length surface normal(normalize(N)).
	//copied from the GoogleAI for transparency
	//Vector3 rayDir = Vector3Normalize(fragment.p - uniform.cameraPosition); // incoming ray direction
	//reflect(rayDir, fragment.n)
	//Vector3 R = rayDir - 2.0 * Vector3DotProduct(fragment.n, rayDir) * fragment.n;

	//is this right?
	Vector3 R = L - 2.0 * Vector3DotProduct(fragment.n, L) * fragment.n;
	float dotNL = fmaxf(Vector3DotProduct(fragment.n, L), 0.0);
	float dotVR = fmaxf(Vector3DotProduct(V, R), 0.0);

	Vector3 lightOutput = Vector3(0.0);
	lightOutput += uniform.light.color * uniform.light.ambient;
	lightOutput += uniform.light.color * uniform.light.diffuse * dotNL;
	lightOutput += uniform.light.color * uniform.light.specular * pow(dotVR, uniform.light.specular_power);
	return lightOutput;
}

Vector3 Shader_PointLight(S3D_Fragment fragment, const S3D_UniformData& uniform) {
	float d = Vector3Length(fragment.p - uniform.light.position);
	float t = 1.0 - Clamp(d / uniform.light.radius, 0.0, 1.0);
	Vector3 lighting = Shader_Phong(fragment, uniform);
	return lighting * t;
}

Vector3 Shader_PointLightIntoNormals(S3D_Fragment fragment, const S3D_UniformData& uniform) {
	float d = Vector3Length(fragment.p - uniform.light.position);
	float t = 1.0 - Clamp(d / uniform.light.radius, 0.0, 1.0);
	Vector3 lighting = Shader_Phong(fragment, uniform);
	lighting *= Shader_Normals(fragment, uniform);
	return lighting * t;
}

Vector3 Shader_SpotLight(S3D_Fragment fragment, const S3D_UniformData& uniform) {
	Vector3 L = Vector3Normalize(uniform.light.position - fragment.p);
	Vector3 D = -1 * uniform.light.direction;
	float dot = Vector3DotProduct(L, D);
	float angle = acos(dot);

	Vector3 lighting = Vector3(0.0);
	if (angle < uniform.light.fov)
	{
		lighting = Shader_PointLight(fragment, uniform);
	}

	return lighting;
}

Vector3 Shader_SpotLightTexture(S3D_Fragment fragment, const S3D_UniformData& uniform) {
	Vector3 L = Vector3Normalize(uniform.light.position - fragment.p);
	Vector3 D = -1 * uniform.light.direction;
	float angle = acos(Vector3DotProduct(L, D));

	Vector3 lighting = Vector3(0.0);
	if (angle < uniform.light.fov)
	{
		lighting = Shader_PointLight(fragment, uniform);
		lighting *= Shader_Texture(fragment, uniform);
	}

	return lighting;
}

class Demo6 : public Demo
{
private:
	S3D_Mesh mesh;
	S3D_Camera camera;
	Image image;

	int currentShader = 6;
	std::array<S3D_FragmentShader, 7> shaders;

public:
	void Load(S3D_Renderer* renderer) final
	{
		//S3D_LoadMeshSphere(&mesh);
		S3D_LoadMeshObj(&mesh, "./assets/meshes/head.obj");
		image = LoadImage("./assets/textures/head.png");
		//assert(image.format == RL_PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
		ImageFlipVertical(&image);

		S3D_CameraLookAt(&camera, { 0.0f, 0.0f, 10.0f }, Vector3Zeros, Vector3UnitY);
		S3D_CameraPerspective(&camera, 90.0f, renderer->width / (float)renderer->height, 0.01f, 1000.0f);

		shaders[0] = Shader_Barycentric;
		shaders[1] = Shader_Positions;
		shaders[2] = Shader_Normals;
		shaders[3] = Shader_TCoords;
		shaders[4] = Shader_Texture;
		shaders[5] = Shader_Lighting;
		shaders[6] = Shader_LitTexture;
	}

	void Unload(S3D_Renderer* renderer) {
		S3D_UnloadMesh(&mesh);
		UnloadImage(image);
	}

	void Update(S3D_Renderer* renderer) final
	{
		S3D_ClearColor(renderer, WHITE);
		S3D_ClearDepth(renderer, 1.0f);
		S3D_CameraUpdate(&camera, 50.0f, 50.0f);

		if (IsKeyPressed(KEY_TAB)) {
			++currentShader %= shaders.size();
		}
		S3D_FragmentShader shader = shaders[currentShader];

		Matrix view = S3D_CameraViewMatrix(camera);
		Matrix proj = S3D_CameraProjMatrix(camera);

		{
			Matrix world = 
				MatrixIdentity();
			Matrix mvp = world * view * proj;

			S3D_UniformData uniform{};
			uniform.world = world;
			uniform.normal = MatrixTranspose(MatrixInvert(Matrix3x3(world))); // <-- explained later
			uniform.mvp = mvp;
			uniform.image = image;
			uniform.cameraPosition = camera.position;

			uniform.light.position = 
				Vector3{ 0.0, 0.0, 0.0 } *
				MatrixTranslate(0.0, 5.0, 5.0) *
				MatrixRotateY(100.0 * DEG2RAD * GetTime());
			uniform.light.color = Vector3Ones;
			//S3D_DrawMeshWireframes(renderer, sphere, mvp, RED);
			S3D_DrawMesh(renderer, mesh, uniform, shader);
		}

	}
};

class Demo7 : public Demo {
private:
	//A2 - Control/Shared variables
	int currentPart = 2;

	S3D_Camera camera;

	//A2 - Part1
	S3D_Mesh sphereMesh;

	void LoadPart1() {
		S3D_LoadMeshSphere(&sphereMesh);
	}
	void UnloadPart1() {
		S3D_UnloadMesh(&sphereMesh);
	}

	//A2 - Part2
	S3D_Mesh cubeMesh;

	void LoadPart2() {
		S3D_LoadMeshCube(&cubeMesh);
	}
	void UnloadPart2() {
		S3D_UnloadMesh(&cubeMesh);
	}

	//A2 - Part3
	S3D_Mesh bridgeMesh;
	Image bridgeTexture;

	void LoadPart3() {
		//this works :)
		//S3D_CustomLoadMeshObjNGons(&bridgeMesh, "./assets/meshes/EO_BridgeNGons.obj");
		S3D_CustomLoadMeshObjQuads(&bridgeMesh, "./assets/meshes/EO_Bridge.obj");
		bridgeTexture = LoadImage("./assets/textures/BridgeTexture.png");
		ImageFlipVertical(&bridgeTexture);
	}
	void UnloadPart3() {
		S3D_UnloadMesh(&bridgeMesh);
		UnloadImage(bridgeTexture);
	}

	//A2 - Part4
	S3D_Mesh couchMesh;

	void LoadPart4() {
		S3D_LoadMeshObj(&couchMesh, "./assets/meshes/Couch.obj");
	}
	void UnloadPart4() {
		S3D_UnloadMesh(&couchMesh);
	}

	//A2 - Part5
	S3D_Mesh headMesh;
	Image headTextureImage;

	void LoadPart5() {
		S3D_LoadMeshObj(&headMesh, "./assets/meshes/head.obj");
		headTextureImage = LoadImage("./assets/textures/head.png");
		//assert(image.format == RL_PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
		ImageFlipVertical(&headTextureImage);
	}
	void UnloadPart5() {
		S3D_UnloadMesh(&headMesh);
		UnloadImage(headTextureImage);
	}
public:
	void Load(S3D_Renderer* renderer) final {
		S3D_CameraLookAt(&camera, { 0.0f, 0.0f, 10.0f }, Vector3Zeros, Vector3UnitY);
		S3D_CameraPerspective(&camera, 90.0f, renderer->width / (float)renderer->height, 0.01f, 1000.0f);
		
		LoadPart1();
		LoadPart2();
		LoadPart3();
		LoadPart4();
		LoadPart5();
	}
	void Unload(S3D_Renderer* renderer) {
		S3D_UnloadMesh(&headMesh);
		UnloadPart1();
		UnloadPart2();
		UnloadPart3();
		UnloadPart4();
		UnloadPart5();
	}
	void Update(S3D_Renderer* renderer) final
	{

		S3D_ClearColor(renderer, WHITE);
		S3D_ClearDepth(renderer, 1.0f);
		S3D_CameraUpdate(&camera, 10.0f, 10.0f);


		//demo contol
		if (IsKeyPressed(KEY_ONE) || IsKeyPressed(KEY_KP_1)) currentPart = 1;
		if (IsKeyPressed(KEY_TWO) || IsKeyPressed(KEY_KP_2)) currentPart = 2;
		if (IsKeyPressed(KEY_THREE) || IsKeyPressed(KEY_KP_3)) currentPart = 3;
		if (IsKeyPressed(KEY_FOUR) || IsKeyPressed(KEY_KP_4)) currentPart = 4;
		if (IsKeyPressed(KEY_FIVE) || IsKeyPressed(KEY_KP_5)) currentPart = 5;
		switch (currentPart) {
		default: 
		case 1:
			UpdatePart1(renderer);
			break;
		case 2:
			UpdatePart2(renderer);
			break;
		case 3:
			UpdatePart3(renderer);
			break;
		case 4:
			UpdatePart4(renderer);
			break;
		case 5:
			UpdatePart5(renderer);
			break;
		}
	}

	void UpdatePart1(S3D_Renderer* renderer) {
		Matrix view = S3D_CameraViewMatrix(camera);
		Matrix proj = S3D_CameraProjMatrix(camera);
		{
			//Shade a sphere based on its barycentric coordinates
			S3D_FragmentShader shader = Shader_Barycentric;
			
			//animate it in a spiral from the outside of the screen to the inside of the screen
			//restart the animation after 3 seconds
			double time = GetTime();
			float lerpFloat = fmod(time, 3.0) / 3.0;
			Matrix world =
				MatrixTranslate(0, Lerp(10.0, 0.0, lerpFloat), 0.0) *
				MatrixRotateZ(100.0 * DEG2RAD * time);
			Matrix mvp = world * view * proj;

			S3D_UniformData uniform{};
			uniform.world = world;
			uniform.normal = MatrixTranspose(MatrixInvert(Matrix3x3(world))); // <-- explained later
			uniform.mvp = mvp;

			S3D_DrawMesh(renderer, sphereMesh, uniform, shader);
		}
	}
	void UpdatePart2(S3D_Renderer* renderer) {
		Matrix view = S3D_CameraViewMatrix(camera);
		Matrix proj = S3D_CameraProjMatrix(camera);
		{
			//position a cube at the origin
			//rotate it continuously about the Y axis
			Matrix world =
				MatrixRotateY(100.0 * DEG2RAD * GetTime());
			Matrix mvp = world * view * proj;

			S3D_UniformData uniform{};
			uniform.world = world;
			uniform.normal = MatrixTranspose(MatrixInvert(Matrix3x3(world))); // <-- explained later
			uniform.mvp = mvp;

			// Apply diffuse lighting lighting to the cube using a white directional light
			// The light should point along the negative Z axis
			S3D_CustomLight light;
			S3D_FragmentShader shader = Shader_DirectionLight;
			//light.position = transform(tLight1, vec3(0.0));
			light.position = Vector3{ 0.0, 0.0, 5.0 };
			light.direction = Vector3Normalize(Vector3{ 0.0, 0.0, -1.0 });
			light.radius = 30.0;
			light.fov = DEG2RAD * (30.0 * 0.5); //use half the angle as its measured from center on both sides 

			light.color = Vector3{ 1.0, 1.0, 1.0 };
			light.ambient = 0.2;
			light.diffuse = 0.75;
			light.specular = 8.0;
			light.specular_power = 64.0;

			uniform.light = light;
			//S3D_DrawMeshWireframes(renderer, sphere, mvp, RED);
			S3D_DrawMesh(renderer, cubeMesh, uniform, shader);
		}
	}
	void UpdatePart3(S3D_Renderer * renderer) {
		Matrix view = S3D_CameraViewMatrix(camera);
		Matrix proj = S3D_CameraProjMatrix(camera);
		{
			//position a cube at the origin
			//rotate it continuously about the Y axis
			float sinTime = sinf(GetTime()) * 0.5 + 0.5;
			Matrix world =
				MatrixIdentity();
				//MatrixRotateY(100.0 * DEG2RAD * GetTime());
				//MatrixTranslate(0, Lerp(10.0, -10.0, sinTime), 0);
			Matrix mvp = world * view * proj;

			S3D_UniformData uniform{};
			uniform.world = world;
			uniform.normal = MatrixTranspose(MatrixInvert(Matrix3x3(world))); // <-- explained later
			uniform.mvp = mvp;

			S3D_CustomLight light;
			S3D_FragmentShader shader = Shader_PointLightIntoNormals;
			uniform.image = bridgeTexture;
			
			light.position = Vector3{ 0.0, Lerp(10.0, -10.0, sinTime), 5.0 };
			light.direction = Vector3Normalize(Vector3{ 0.0, 0.0, -1.0 });
			light.radius = 15.0;
			light.fov = DEG2RAD * (30.0 * 0.5); //use half the angle as its measured from center on both sides 

			light.color = Vector3{ 1.0, 1.0, 1.0 };
			light.ambient = 0.25;
			light.diffuse = 0.75;
			light.specular = 1.0;
			light.specular_power = 64.0;

			uniform.light = light;
			S3D_DrawMesh(renderer, bridgeMesh, uniform, shader);
		}
	}
	void UpdatePart4(S3D_Renderer* renderer) {
		Matrix view = S3D_CameraViewMatrix(camera);
		Matrix proj = S3D_CameraProjMatrix(camera);
		{
			//position a cube at the origin
			//rotate it continuously about the Y axis
			float sinTime = sinf(GetTime()) * 0.5 + 0.5;
			Matrix world =
				MatrixIdentity();
			//MatrixRotateY(100.0 * DEG2RAD * GetTime());
			//MatrixTranslate(0, Lerp(10.0, -10.0, sinTime), 0);
			Matrix mvp = world * view * proj;

			S3D_UniformData uniform{};
			uniform.world = world;
			uniform.normal = MatrixTranspose(MatrixInvert(Matrix3x3(world))); // <-- explained later
			uniform.mvp = mvp;
			//uniform.image = bridgeTexture;

			//Import a different custom 3D model by loading an obj file.
			//Apply a spotlight to it.
			S3D_CustomLight light;
			//S3D_FragmentShader shader = Shader_Positions;
			S3D_FragmentShader shader = Shader_SpotLight;
			// The spotlight must be positioned at(0, 8, 0), 
			// point along the -y axis, have a radius of 10	units, and have a cutoff angle of 45 degrees.
			light.position = Vector3{ 0.0, 8.0, 0.0 };
			light.direction = Vector3Normalize(Vector3{ 0.0, -1.0, 0.0 });
			light.radius = 10.0;
			light.fov = DEG2RAD * (45.0 * 0.5); //use half the angle as its measured from center on both sides 
			light.color = Vector3{ 1.0, 0.5, 1.0 };

			light.ambient = 0.05;
			light.diffuse = 0.75;
			light.specular = 0.0;
			light.specular_power = 4.0;

			uniform.light = light;
			//S3D_DrawMeshWireframes(renderer, couchMesh, mvp, BLACK);
			S3D_DrawMesh(renderer, couchMesh, uniform, shader);
		}
	}
	void UpdatePart5(S3D_Renderer* renderer) {
		Matrix view = S3D_CameraViewMatrix(camera);
		Matrix proj = S3D_CameraProjMatrix(camera);
		double time = GetTime();
		//Step 1: Rotate a "sun" sphere about the scene
		Matrix sunWorld;
		{			
			//float lerpFloat = fmod(time, 3.0) / 3.0;
			sunWorld =
				MatrixTranslate(0, 10.0, 0.0) *
				MatrixRotateZ(100.0 * DEG2RAD * time);
			Matrix mvp = sunWorld * view * proj;


			S3D_DrawMeshWireframes(renderer, sphereMesh, mvp, YELLOW);
		}
		//Step 1.5: Rotate a cube around the sun
		{
			Matrix world =
				MatrixTranslate(2.0, 0.0, 2.0 * sin(time)) *
				MatrixRotateZ(20 * DEG2RAD * time) *
				sunWorld;
			Matrix mvp = world * view * proj;

			S3D_DrawMeshWireframes(renderer, cubeMesh, mvp, BLUE);
		}
		//Step 2: Render the face. It will rest directly above the bridge, and have its normal texture
		{
			float bounceFloat = sin(time) * 0.5 + 0.5;
			float slideFloat = cos(time) * 0.5 + 0.5;
			Matrix world =
				MatrixRotateY(150.0 * DEG2RAD * time) *
				MatrixTranslate(Lerp(-6.0, 6.0, slideFloat), Lerp(1.0, 3.0, bounceFloat), 0.0);
			Matrix mvp = world * view * proj;
			S3D_UniformData uniform{};
			uniform.world = world;
			uniform.normal = MatrixTranspose(MatrixInvert(Matrix3x3(world))); // <-- explained later
			uniform.mvp = mvp;

			S3D_FragmentShader shader = Shader_Texture;
			uniform.image = headTextureImage;
			
			S3D_DrawMesh(renderer, headMesh, uniform, shader);
		}
		//Step 3: Render the Bridge, just beneath the head. Have the Sun cast a wide spotlight down at it.
		{
			Matrix world =
				MatrixScale(5.0, 5.0, 5.0) *
				MatrixTranslate(0.0, -1.0, 0.0);
				

			Matrix mvp = world * view * proj;

			S3D_UniformData uniform{};
			uniform.world = world;
			uniform.normal = MatrixTranspose(MatrixInvert(Matrix3x3(world))); // <-- explained later
			uniform.mvp = mvp;

			S3D_FragmentShader shader = Shader_SpotLightTexture;
			//S3D_FragmentShader shader = Shader_Barycentric;
			uniform.image = bridgeTexture;

			S3D_CustomLight light;
			light.position = Vector3Zeros * sunWorld;
			//light is always pointing towards the middle
			light.direction = Vector3Normalize(Vector3Zeros - light.position);
			light.radius = 20.0;
			light.fov = DEG2RAD * (15.0 * 0.5); //use half the angle as its measured from center on both sides 

			light.color = Vector3{ 1.0, 1.0, 1.0 };

			light.ambient = 0.05;
			light.diffuse = 0.95;
			light.specular = 1.0;
			light.specular_power = 8.0;
			uniform.light = light;

			S3D_DrawMesh(renderer, bridgeMesh, uniform, shader);
		}
	}
};