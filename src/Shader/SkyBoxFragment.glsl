#version 330 core
out vec4 FragColor;

in vec3 TexCoords;


layout (std140) uniform DirLight
{
	vec3 direction;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

struct Material
{
    samplerCube skybox;
};

uniform Material material;


vec4 GetDirLight(vec4 diffuseColor)
{
    vec3 increasedAmbientLight = diffuse.xyz + vec3(0.1, 0.1, 0.1);
    vec3 localAmbient = ambient.rgb * increasedAmbientLight.xyz; 


	return vec4(localAmbient * diffuseColor.xyz, 1.f); 
}

void main()
{    
    vec4 diffColor = texture(material.skybox, TexCoords);
    FragColor = GetDirLight(diffColor);
}