
static void S3D_LoadMeshPar(S3D_Mesh* mesh, par_shapes_mesh* par)
{
	mesh->indices.resize((size_t)par->ntriangles * 3);
	mesh->positions.resize((size_t)par->npoints);
	mesh->normals.resize((size_t)par->npoints);
	mesh->tcoords.resize((size_t)par->npoints);

	memcpy(mesh->indices.data(), par->triangles, sizeof(uint16_t) * par->ntriangles * 3);
	memcpy(mesh->positions.data(), par->points, sizeof(Vector3) * par->npoints);
	memcpy(mesh->normals.data(), par->normals, sizeof(Vector3) * par->npoints);
	memcpy(mesh->tcoords.data(), par->tcoords, sizeof(Vector2) * par->npoints);
}

void S3D_FinishParMesh(par_shapes_mesh* mesh, int stacks, int slices) {
	//these variables matter for some reason?
	//for constructing a cylinder-adjacent shape, it determines top-face edge verticies (slices), and long-end loops (stacks)
	float uv[2];
	mesh->tcoords = PAR_CALLOC(float, 2 * mesh->npoints);
	float* uvs = mesh->tcoords;
	for (int stack = 0; stack < stacks + 1; stack++) {
		uv[0] = (float)stack / stacks;
		for (int slice = 0; slice < slices + 1; slice++) {
			uv[1] = (float)slice / slices;
			*uvs++ = uv[0];
			*uvs++ = uv[1];
		}
	}

	par_shapes__compute_welded_normals(mesh);
}


void S3D_LoadMeshPlane(S3D_Mesh* mesh)
{
	par_shapes_mesh* par = par_shapes_create_plane(1, 1);
	par_shapes_translate(par, -0.5f, -0.5f, 0.0f);
	S3D_LoadMeshPar(mesh, par);
	par_shapes_free_mesh(par);
}

void S3D_LoadMeshSphere(S3D_Mesh* mesh)
{
	par_shapes_mesh* par = par_shapes_create_parametric_sphere(8, 8);
	
	S3D_LoadMeshPar(mesh, par);
	par_shapes_free_mesh(par);
}

//custom, make a cube and center it at 50%,50%,50% ?
void S3D_LoadMeshCube(S3D_Mesh* mesh) {
	par_shapes_mesh* par = par_shapes_create_cube();
	par_shapes_translate(par, -0.5f, -0.5f, -0.5f);
	S3D_FinishParMesh(par, 1, 1);
	S3D_LoadMeshPar(mesh, par);
	par_shapes_free_mesh(par);
}

void S3D_LoadMeshObj(S3D_Mesh* mesh, const char* path)
{
	fastObjMesh* obj = fast_obj_read(path);

	size_t vertex_count = (size_t)obj->index_count;
	Vector3* positions = (Vector3*)obj->positions;
	Vector3* normals = (Vector3*)obj->normals;
	Vector2* tcoords = (Vector2*)obj->texcoords;

	mesh->positions.resize(vertex_count);
	mesh->normals.resize(vertex_count);
	mesh->tcoords.resize(vertex_count);
	mesh->indices.resize(vertex_count);
	for (size_t i = 0; i < vertex_count; i++)
	{
		fastObjIndex index = obj->indices[i];
		mesh->positions[i] = positions[index.p];
		mesh->normals[i] = normals[index.n];
		mesh->tcoords[i] = tcoords[index.t];
		mesh->indices[i] = i;
	}

	fast_obj_destroy(obj);
}
void S3D_CustomLoadMeshObjQuads(S3D_Mesh* mesh, const char* path)
{
	fastObjMesh* obj = fast_obj_read(path);
	//step 1: get our vertex count. Compared to Blender Quads, this should always be faces * 4.
	// in test model; 280 faces = 1120 indicies
	// Great Success!
	size_t incomingVertexCount = (size_t)obj->index_count;

	size_t meshFinalVertexCount = incomingVertexCount * 6 / 4;
	Vector3* positions = (Vector3*)obj->positions;
	Vector3* normals = (Vector3*)obj->normals;
	Vector2* tcoords = (Vector2*)obj->texcoords;

	//and, for the resize, I need to manually 4:6 the indicies vector (turning 1 quad into 2 triangles)
	mesh->positions.resize(meshFinalVertexCount);
	mesh->normals.resize(meshFinalVertexCount);
	mesh->tcoords.resize(meshFinalVertexCount);
	mesh->indices.resize(meshFinalVertexCount);
	//now, into each of our S3D_Mesh arrays, we need to put our newly split quads information in
	//by converting them into 2 sets of 3
	for (size_t quad = 0; quad < incomingVertexCount / 4; quad++) {
		int quadIndex = quad * 4;
		fastObjIndex v0 = obj->indices[quadIndex + 0];
		fastObjIndex v1 = obj->indices[quadIndex + 1];
		fastObjIndex v2 = obj->indices[quadIndex + 2];
		fastObjIndex v3 = obj->indices[quadIndex + 3];
		//points are in clockwise? order: 0 -> 1 -> 2 -> 3
		//so it should instead be 0-1-2, 0-3-2
		fastObjIndex newTris[6] = { v0, v1, v2, v0, v2, v3 };
		for (int i = 0; i < 6; i++) {
			fastObjIndex index = newTris[i];
			int offset = quad * 6;
			mesh->positions[i + offset] = positions[index.p];
			mesh->normals[i + offset] = normals[index.n];
			mesh->tcoords[i + offset] = tcoords[index.t];
			mesh->indices[i + offset] = i + offset;
		}
	}

	fast_obj_destroy(obj);
}

void S3D_UnloadMesh(S3D_Mesh* mesh)
{
	mesh->indices.clear();
	mesh->positions.clear();
	mesh->normals.clear();
	mesh->tcoords.clear();
}
