#version 330 core


struct RenderMode {
     int DebugMode;
	 int DepthTestMode;
	 int LightsOff;
	 int Full_LightsAndReflection;
};


layout (std140) uniform DirLight
{
	vec3 direction;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};


uniform RenderMode rm;

struct Material {
    float shininess;
	float ior;
	sampler2D texture_diffuse1;
    sampler2D texture_diffuse2;
	sampler2D texture_diffuse3;
    sampler2D texture_specular1;
	sampler2D texture_specular2;
	samplerCube skybox; 
	sampler2D texture_shadowmap;
	vec4 color;
	bool useColor;
	bool useSpecular;
	bool castShadow;
}; 
  
uniform Material material;

struct SpotLight {
	vec3 position;
	vec3 direction;
	float outerCutoff;
	float innerCutoff;
	
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;

	float constant;
    float linear;
    float quadratic;	
};

struct PointLight
{
	vec3 position;		
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;

	float constant;
    float linear;
    float quadratic;	
};

#define MAX_POINTLIGHTS  10
#define MAX_SPOTLIGHTS  1

uniform PointLight pointLight[MAX_POINTLIGHTS];
uniform SpotLight spotLight[MAX_SPOTLIGHTS];
uniform vec3 viewPos;
uniform int hasTexture;
uniform int HasReflectionTexture;

in VS_OUT
{
     vec3 position;
     vec3 FragPos;
     vec3 FragmentShader_Normal;
     vec4 GeometryShader_normal;
     vec2 texCoord;
	 mat4 View;
	 vec4 FragPosLightSpace;
} fs_in;



out vec4 FragColor;

float near = 0.1;
float far = 6000;

float LinearizeDepth(float depth)
{
	 float z = depth * 2.0 - 1.0; // back to NDC 
	 return (2.0 * near * far) / (far + near - z * (far - near));
}


float ShadowCalculation(vec4 fragPosLightSpace, vec3 lightDir)
{
    vec3 projCoords = fragPosLightSpace.xyz / fragPosLightSpace.w;
	projCoords = projCoords * 0.5 + 0.5; 
	float closestDepth = texture(material.texture_shadowmap, projCoords.xy).r;  
	float currentDepth = projCoords.z;  
	float bias = max(0.05 * (1.0 - dot(fs_in.FragmentShader_Normal, lightDir)), 0.005);  
	float shadow = currentDepth - bias > closestDepth  ? 1.0 : 0.0;  

	if (projCoords.z > 1.f)
	{
		shadow = 0.f;
	}

	if (material.castShadow) return shadow;
	else
	{
		return 0;
	}
}


vec3 GetDirLight(vec3 Normal, vec3 viewDir, vec4 diffuseColor, vec3 specularColor)
{
	vec3 localAmbient;
	vec3 localDiffuse;
	vec3 localSpecular;

	
	vec3 lightDir = normalize(-direction.xyz);

	//Diffuse calculation
	float diff = max(dot(Normal, lightDir), 0.0);

	//Specular calculation
	vec3 halfwayDir = normalize(lightDir + viewDir);
	float spec = pow(max(dot(Normal, halfwayDir), 0.0), material.shininess);

	//Shadow
	float shadow = ShadowCalculation(fs_in.FragPosLightSpace, lightDir);

	if (!material.useColor) {

		localAmbient = ambient.rgb * diffuseColor.xyz; 
		localDiffuse = diffuse.rgb * diff *  diffuseColor.xyz;
		localSpecular = specular.rgb * spec * specularColor;
	}

	else {
		
		localAmbient = ambient.rgb * material.color.rgb; 
		localDiffuse = diffuse.rgb * diff *  material.color.rgb;
		localSpecular = specular.rgb * spec * material.color.rgb;
	}

	return (localAmbient + (1.0f - shadow) * (localDiffuse + localSpecular));
}

vec3 GetPointLight(PointLight light, vec3 Normal, vec3 fragPos, vec3 viewDir, vec4 diffuseColor, vec3 specularColor)
{
	vec3 ambient;
	vec3 diffuse;
	vec3 specular;

	vec3 lightToFragmentDirection = normalize(light.position - fs_in.FragPos);

	//Diffuse calculation
	float diff = max(dot(Normal, lightToFragmentDirection), 0.0);

	//Specular calculation
	vec3 halfwayDirection = normalize(lightToFragmentDirection + viewDir);
	//vec3 reflectDir = reflect(-lightToFragmentDirection, Normal);
	float spec = pow(max(dot(Normal, halfwayDirection), 0.0), material.shininess);

	float dist = length(light.position - fs_in.FragPos);
	float atenuation = 1.0 / (light.constant + light.linear * dist +  light.quadratic * (dist * dist)); 

	if (!material.useColor) {
		
		ambient = light.ambient * diffuseColor.xyz;
		diffuse = light.diffuse * diff * diffuseColor.xyz;
		specular = light.specular * spec * specularColor;
	}

	else {
		ambient = light.ambient * material.color.rgb; 
		diffuse = light.diffuse * diff *  material.color.rgb;
		specular = light.specular * spec * material.color.rgb;
	}

	ambient *= atenuation;
	diffuse *= atenuation;
	specular *= atenuation;

	return ambient + diffuse + specular;
}


vec3 GetSpotLight(SpotLight light, vec3 normal, vec3 fragPos, vec3 viewDir,  vec4 diffuseColor, vec3 specularColor)
{
	vec3 ambient;
	vec3 diffuse;
	vec3 specular;

	vec3 lightToFragmentDirection = normalize(light.position - fs_in.FragPos);

	//Diffuse calculation
	float diff = max(dot(normal, lightToFragmentDirection), 0.0);


	//Specular calculation
	//vec3 reflectDir = reflect(-lightToFragmentDirection, normal);
	vec3 halfwayDirection = normalize(lightToFragmentDirection + normal);
	float spec = pow(max(dot(normal, halfwayDirection), 0.0), material.shininess);

	float dist = length(light.position - fs_in.FragPos);
	float atenuation = 1.0 / (light.constant + light.linear * dist +  light.quadratic * (dist * dist)); 

	float theta = dot(lightToFragmentDirection, normalize(-light.direction));
	float epsilon = light.innerCutoff - light.outerCutoff;
	float intensity = clamp((theta - light.outerCutoff) / epsilon, 0.0, 1.0);


	if (!material.useColor) {
		ambient = light.ambient * diffuseColor.xyz;
		diffuse = light.diffuse * diff * diffuseColor.xyz;
		specular = light.specular * spec * specularColor;
	}
	 
	 else {
		ambient = light.ambient *  material.color.rgb; 
		diffuse = light.diffuse * diff *  material.color.rgb;
		specular = light.specular * spec * material.color.rgb;
	}

	ambient *= atenuation * intensity;
	diffuse *= atenuation * intensity;
	specular *= atenuation * intensity;

	return ambient + diffuse + specular;
}

float GetFinalAlphaValue(vec4 diffuseColor, Material material)
{
	if (hasTexture == 1)
	{
		return diffuseColor.a;
	}

	else
	{
		return material.color.a;
	}
}


vec3 GetFullLitColorResult(vec4 diffuseColor)
{
	vec3 normal = normalize(fs_in.FragmentShader_Normal);
	vec3 viewDir = normalize(viewPos - fs_in.FragPos);
	vec3 result = vec3(0);
	vec3 specularColor =  vec3(0);
	
	if (material.useSpecular) 
	{
		specularColor = vec3(texture(material.texture_specular1, fs_in.texCoord));
	}

	result += GetDirLight(normal, viewDir, diffuseColor, specularColor);

	for (int i = 0; i < MAX_POINTLIGHTS; i++)
	{
		result += GetPointLight(pointLight[i], normal, fs_in.FragPos, viewDir, diffuseColor, specularColor);
	}

	for (int i = 0; i < MAX_SPOTLIGHTS; i++)
	{
		result += GetSpotLight(spotLight[i], normal, fs_in.FragPos, viewDir, diffuseColor, specularColor);
	}

	return result;
}


void main()
{
	if (rm.DebugMode == 1)
	{
		FragColor =  vec4(fs_in.texCoord, 0.0, 1.0);
		return;
	}

	//Turn On Depth Test Mode
	if (rm.DepthTestMode == 1)
	{
		float depth = LinearizeDepth(gl_FragCoord.z) / far; 
		FragColor = vec4(vec3(depth), 1.0);
		return;
	}

	//Discard fragmets
	vec4 diffuseColor = vec4(texture(material.texture_diffuse1, fs_in.texCoord));

	if (diffuseColor.a < 0.1)
	{
		discard;
	}

	//Turn Off lit mode
	if (rm.LightsOff == 1)
	{
		if (!material.useColor) {
			FragColor =  vec4(texture(material.texture_diffuse1, fs_in.texCoord));
		}

		else
		{
			FragColor =  vec4(material.color);
		}

		return;
	}

	if (rm.Full_LightsAndReflection == 1 && HasReflectionTexture == 1) {
		vec3 I = normalize(fs_in.position);
		vec3 viewR = reflect(I, normalize(fs_in.FragmentShader_Normal));
		vec3 worldR = inverse(mat3(fs_in.View)) * viewR;
		//vec3 R = refract(I, normalize(Normal), ratio);

		vec4 reflectionColor =  vec4(texture(material.skybox, worldR).rgb, 1.0);
		FragColor = mix(vec4(GetFullLitColorResult(diffuseColor), GetFinalAlphaValue(diffuseColor, material)), reflectionColor, 0.5);
		return;
	}

	else if (rm.Full_LightsAndReflection == 1 && HasReflectionTexture == 0)
	{	
		FragColor = vec4(GetFullLitColorResult(diffuseColor), GetFinalAlphaValue(diffuseColor, material));
	}
}