#include "Gyros/Render/Shader/Shader.h"
#include "Gyros/Render/Texture/Texture.h"
#include <glad/glad.h>
#include <fstream>
#include <glm/gtc/type_ptr.hpp>

#define UNIFORM(uniformID) glGetUniformLocation(this->m_id, uniformID.c_str())

namespace Gyros {

	static unsigned int CompileShader(unsigned int type, const std::string& source) {
		unsigned int shader = glCreateShader(type);

		const char* shaderSource = source.c_str();
		glShaderSource(shader, 1, &shaderSource, nullptr);
		glCompileShader(shader);

		int success;
		glGetShaderiv(shader, GL_COMPILE_STATUS, &success);


		if (!success) {
			char infoLog[1024];
			glGetShaderInfoLog(shader, 1024, nullptr, infoLog);

			throw std::runtime_error(std::format("Unable to compile shader({0}): {1}", (type == GL_VERTEX_SHADER ? "Vertex" : (type == GL_GEOMETRY_SHADER ? "Geometry" : "Fragment")), infoLog));
		}

		return shader;
	}

	static unsigned int MakeShaderProgram(const std::string& vertexSource, const std::string& geometrySource, const std::string& fragmentSource) {
		unsigned int vertexShader = CompileShader(GL_VERTEX_SHADER, vertexSource);
		unsigned int geometryShader = geometrySource.empty() ? 0 : CompileShader(GL_GEOMETRY_SHADER, geometrySource);
		unsigned int fragmentShader = CompileShader(GL_FRAGMENT_SHADER, fragmentSource);

		unsigned int shaderProgram;
		shaderProgram = glCreateProgram();


		glAttachShader(shaderProgram, vertexShader);
		glAttachShader(shaderProgram, fragmentShader);

		if (geometryShader != 0)
			glAttachShader(shaderProgram, geometryShader);

		glLinkProgram(shaderProgram);


		int success;
		glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
		if (!success) {
			char infoLog[1024];
			glGetProgramInfoLog(shaderProgram, 1024, nullptr, infoLog);
			throw std::runtime_error(std::format("Unable to make shaders program: {0}", infoLog));
		}

		glDeleteShader(vertexShader);
		glDeleteShader(fragmentShader);

		if (geometryShader != 0)
			glDeleteShader(geometryShader);

		return shaderProgram;
	}

	Shader::Shader(const std::string& vertexSource, const std::string& fragmentSource, AssetHandle handle) : Shader(vertexSource, "", fragmentSource, handle) {}
	Shader::Shader(const std::string& vertexSource, const std::string& geometrySource, const std::string& fragmentSource, AssetHandle handle) : Asset(AssetType(typeid(Shader)), handle) {
		m_id = MakeShaderProgram(vertexSource, geometrySource, fragmentSource);

		GLint uniformAmount;
		glGetProgramiv(m_id, GL_ACTIVE_UNIFORMS, &uniformAmount);

		int slot = 0;
		for (GLint i = 0; i < uniformAmount; i++) {
			THROW_IF(slot >= GetMaxTextureSlot());
			
			char name[512];
			GLint size;
			GLenum type;

			glGetActiveUniform(m_id, i, sizeof(name), nullptr, &size, &type, name);
			if (!(type == GL_SAMPLER_2D || type == GL_SAMPLER_2D_ARRAY || type == GL_SAMPLER_3D || type == GL_SAMPLER_CUBE || type == GL_SAMPLER_CUBE_MAP_ARRAY))
				continue;

			m_cachedBindingPoints.push_back(std::make_pair(glGetUniformLocation(m_id, name), slot++));
		}
	}

	Shader::~Shader() {
		glDeleteProgram(m_id);
	}

	Shader::Shader(Shader&& other) noexcept : Asset(AssetType(typeid(Shader)), other.m_handle) {
		m_id = std::exchange(other.m_id, 0);
	}

	Shader& Shader::operator=(Shader&& other) noexcept {
		m_id = std::exchange(other.m_id, 0);
		m_handle = std::exchange(other.m_handle, INVALID_ASSET);
		return *this;
	}

	int Shader::GetUniformInt(const std::string& uniformID) {
		int value = -1;
		glGetUniformiv(m_id, UNIFORM(uniformID), &value);
		return value;
	}

	void Shader::Use() {
		glUseProgram(m_id);
		for (const auto& [uniformLocation, bindingPoint] : m_cachedBindingPoints)
			glUniform1i(uniformLocation, bindingPoint);
	}

	void Shader::_SetUniform(const std::string& uniformID, int value) {
		glProgramUniform1i(m_id, UNIFORM(uniformID), value);
	}

	void Shader::_SetUniform(const std::string& uniformID, unsigned int value) {
		glProgramUniform1ui(m_id, UNIFORM(uniformID), value);
	}

	void Shader::_SetUniform(const std::string& uniformID, float value) {
		glProgramUniform1f(m_id, UNIFORM(uniformID), value);
	}

	void Shader::_SetUniform(const std::string& uniformID, const glm::vec2& value) {
		glProgramUniform2fv(m_id, UNIFORM(uniformID), 1, glm::value_ptr(value));
	}

	void Shader::_SetUniform(const std::string& uniformID, const glm::vec3& value) {
		glProgramUniform3fv(m_id, UNIFORM(uniformID), 1, glm::value_ptr(value));
	}
	void Shader::_SetUniform(const std::string& uniformID, const glm::vec4& value) {
		glProgramUniform4fv(m_id, UNIFORM(uniformID), 1, glm::value_ptr(value));
	}

	void Shader::_SetUniform(const std::string& uniformID, const glm::mat3& value) {
		glProgramUniformMatrix3fv(m_id, UNIFORM(uniformID), 1, GL_FALSE, glm::value_ptr(value));
	}
	void Shader::_SetUniform(const std::string& uniformID, const glm::mat4& value) {
		glProgramUniformMatrix4fv(m_id, UNIFORM(uniformID), 1, GL_FALSE, glm::value_ptr(value));
	}
}