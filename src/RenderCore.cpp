#pragma once
#include "RenderCore.h"

uint32_t RenderCore::createMesh(const MeshRawData& raw) {
	Mesh mesh;
	mesh.index_count = raw.indices.size();
	mesh.is_valid = true;

	uint32_t vertex_count = static_cast<uint32_t>(raw.vertices.size());
	uint32_t vertex_size = raw.vertex_size_in_bytes;

	glGenVertexArrays(1, &mesh.vao);
	glBindVertexArray(mesh.vao);

	glGenBuffers(1, &mesh.vbo);
	glBindBuffer(GL_ARRAY_BUFFER, mesh.vbo);
	glBufferData(GL_ARRAY_BUFFER, vertex_count * vertex_size, raw.vertices.data(), GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, vertex_size, (void*)0);
	glEnableVertexAttribArray(0);

	glGenBuffers(1, &mesh.ebo);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh.ebo);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, mesh.index_count * sizeof(unsigned int), raw.indices.data(), GL_STATIC_DRAW);

	glBindVertexArray(0);

	uint32_t index;
	if (free_meshes.empty()) {
		index = mesh_vault.size();
		mesh_vault.push_back(mesh);
	}
	else {
		index = free_meshes.back();
		free_meshes.pop_back();
		mesh_vault[index] = mesh;
	}

	return index;
}
void RenderCore::deleteMesh(uint32_t mesh_index) {
	if (mesh_index >= mesh_vault.size() || !mesh_vault[mesh_index].is_valid)
		return;

	Mesh& mesh = mesh_vault[mesh_index];

	glDeleteVertexArrays(1, &mesh.vao);
	glDeleteBuffers(1, &mesh.vbo);
	glDeleteBuffers(1, &mesh.ebo);

	mesh.vao = 0;
	mesh.vbo = 0;
	mesh.ebo = 0;
	mesh.index_count = 0;
	mesh.is_valid = false;

	free_meshes.push_back(mesh_index);
}