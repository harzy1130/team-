#pragma once
#include "Constants/Constants.h"

//このクラスはシングルトン化予定
class C_TextureLoader
{
public:
	bool  LoadTexture(KdTexture*& a_texture, const std::string& a_nickName, const std::string& a_path)
	{
		if (a_nickName.empty() && a_path.empty())return false;
		if (!a_nickName.empty())
		{
			if (m_nickNameMap.find(a_nickName) != m_nickNameMap.end())
			{
				a_texture = m_textureMap[m_nickNameMap[a_nickName]].get();
				return true;
			}
			else if (!a_path.empty())
			{
				if (m_textureMap.find(a_path) != m_textureMap.end())
				{
					m_nickNameMap[a_nickName] = a_path;
					a_texture = m_textureMap[a_path].get();
					return true;
				}
				else
				{
					std::unique_ptr<KdTexture> tex = std::make_unique<KdTexture>();
					if (!tex->Load(a_path))
					{
						tex->Release();
						return false;
					}
					m_textureMap[a_path] = std::move(tex);
					m_nickNameMap[a_nickName] = a_path;
					a_texture = m_textureMap[a_path].get();
					return true;
				}
			}
		}
		else if (!a_path.empty())
		{
			if (m_textureMap.find(a_path) != m_textureMap.end())
			{
				a_texture = m_textureMap[a_path].get();
				return true;
			}
			else
			{
				auto tex = std::make_unique<KdTexture>();
				if (!tex->Load(a_path))
				{
					OutputDebugStringA(("Failed to load texture: " + a_path + "\n").c_str());
					return false;
				}
				m_textureMap[a_path] = std::move(tex);
				a_texture = m_textureMap[a_path].get();
				return true;
			}
		}
		return false;
	}

	static C_TextureLoader& GetInstance()
	{
		static C_TextureLoader instance;
		return instance;
	}

private:
	C_TextureLoader()
	{};

	~C_TextureLoader() 
	{
		for (auto& tex : m_textureMap)
		{
			tex.second->Release();
		}
		m_textureMap.clear();
	};
	

	//firstはpath、secondはtexture
	std::map<std::string, std::unique_ptr<KdTexture>> m_textureMap;
	//firstはnickName、secondはpath
	std::map<std::string ,std::string> m_nickNameMap;

};

#define TEXTURE_LOADER C_TextureLoader::GetInstance()