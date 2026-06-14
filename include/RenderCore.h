#pragma once

#include <glad/glad.h>
#include <SDL.h>
#include <glm/glm.hpp>

#include <vector>
#include <string>

struct Vertex {
	glm::vec3 position;
};

struct Mesh {
	uint32_t vao;
	uint32_t vbo;
	uint32_t ebo;

	uint32_t index_count = 0;
	bool is_valid = false;
};
struct MeshRawData {
	std::vector<Vertex> vertices;
	std::vector<uint32_t> indices;

	uint32_t vertex_size_in_bytes;
};

struct Texture {

};

struct Shader {
	uint32_t shader;
};
struct RawShaderData {
	std::string vertSource;
	std::string fragSource;

	RawShaderData();
};

struct Material {
	uint32_t shader;
	Texture tex0;
	Texture tex1;
	Texture tex2;
	Texture tex3;
};

class RenderCore {
private:
	std::vector<Mesh> mesh_vault;
	std::vector<uint32_t> free_meshes;

	std::vector<Texture> texture_vault;
	std::vector<uint32_t> free_textures;

	std::vector<Shader> shader_vault;
	std::vector<uint32_t> free_shaders;

	std::vector<Material> material_vault;
	std::vector<uint32_t> free_materials;

	glm::mat4 cameraMatrix;

public:
	inline void setCameraMatrix(glm::mat4& matrix) {
		cameraMatrix = matrix;
	}

	uint32_t createMesh(const MeshRawData& raw);
	void deleteMesh(uint32_t mesh_index);

	void createMaterial();
};
