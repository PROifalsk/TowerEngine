#pragma once

#include <glad/glad.h>
#include <SDL.h>
#include <glm/glm.hpp>

#include <string>
#include <memory>
#include <vector>

typedef int32_t RegistryID;

template <typename T>
struct Vault {
private:
	std::vector<T> data;
	std::vector<RegistryID> free_elements;

public:
	Vault() {
		data.reserve(256);
		free_elements.reserve(64);
	}
	~Vault() {
		clear();
	}

	inline RegistryID addElement(T& element) {
		RegistryID id;
		if (free_elements.empty()) {
			id = data.size();
			data.push_back(element);
		}
		else {
			id = free_elements.back();
			free_elements.pop_back();
			data[id] = element;
		}
		return id;
	}

	inline T& getElement(RegistryID id) {
		return &data[id];
	}

	inline void removeElement(RegistryID id) {
		data[id] = T{};
		free_elements.push_back(id);
	}

	inline void clear() {
		data.clear();
		free_elements.clear();
	}
};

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
struct TextureRawData {

};

struct Shader {
	uint32_t shader;
};
struct ShaderRawData {
	std::string vertSource;
	std::string fragSource;
};

struct Material {
	uint32_t shader;
	Texture tex0;
	Texture tex1;
	Texture tex2;
	Texture tex3;
};
struct MaterialRawData {

};

class RegistrySystem {
public:
	Vault<Mesh> mesh_vault;
	Vault<Texture> texture_vault;
	Vault<Shader> shader_vault;
	Vault<Material> material_vault;

	RegistrySystem();
	~RegistrySystem();

	RegistryID createMesh(std::string path);
	RegistryID createTexture(std::string path);
	RegistryID createShader(std::string path);
	RegistryID createMaterial(std::string path);
};