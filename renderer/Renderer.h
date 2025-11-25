#pragma once

#include <vector>
#include "Mesh.h"
#include "Shader.h"

class Renderer
{
public:
	Renderer();
	~Renderer();
	void Initialise();
	void AddToBatch(Mesh* mesh);
	void Clear();
	void RenderMeshes(const glm::mat4& model, const  glm::mat4& view, const  glm::mat4& projection);
	void SetSolidRenderingParams();
	void SetTransparentRenderingParams();
	// void SetWaterRenderingParams;
private:
	void InitTexture();
	void ActivateTexture();
private:
	Shader m_shader;
	GLuint m_blocksTextureAtlas = 0;
	std::vector<Mesh*> m_batchQueue;
};