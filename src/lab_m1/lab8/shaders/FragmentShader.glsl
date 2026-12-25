#version 330

// Input
in vec3 world_position;
in vec3 world_normal;

// Uniforms for light properties
uniform vec3 light_direction;
uniform vec3 light_position;
uniform vec3 eye_position;

uniform float material_kd;
uniform float material_ks;
uniform int material_shininess;

// TODO(student): Declare any other uniforms
uniform vec3 object_color;
uniform bool spotlight_activat;

uniform vec3 light_position_2;


// Output
layout(location = 0) out vec4 out_color;





vec3 point_light_contribution(vec3 light_position, vec3 light_color)
{


    // TODO(student): Define ambient, diffuse and specular light components
    vec3 L = normalize( light_position - world_position );
    vec3 V = normalize( eye_position - world_position );
    vec3 H = normalize( L + V );

    float ambient_light = 0.25 * material_kd;
    
    float diffuse_light = material_kd * max (dot(world_normal,L), 0);;

    float specular_light = 0;
    // It's important to distinguish between "reflection model" and
    // "shading method". In this shader, we are experimenting with the Phong
    // (1975) and Blinn-Phong (1977) reflection models, and we are using the
    // Phong (1975) shading method. Don't mix them up!
    if (diffuse_light > 0)
    {
        specular_light = material_ks * pow(max(dot(world_normal, H), 0.0), material_shininess);
    }

    // TODO(student): If (and only if) the light is a spotlight, we need to do
    // some additional things.

    // TODO(student): Compute the total light. You can just add the components
    // together, but if you're feeling extra fancy, you can add individual
    // colors to the light components. To do that, pick some vec3 colors that
    // you like, and multiply them with the respective light components.

    float d = distance(light_position, world_position);
    float atenuare = 1.0 / (d * d);
    
    // float light = ambient_light + atenuare * (diffuse_light + specular_light);
    
    float light = ambient_light;

    if (spotlight_activat)
    {
        float unghi_cutoff = 30.0f;
        float spot_light = dot(-L, normalize(light_direction));
        float spot_light_limit = cos(unghi_cutoff);

        if (spot_light > spot_light_limit)
        {
            float linear_att = (spot_light - spot_light_limit) / (1.0 - spot_light_limit);
            float light_att_factor = pow(linear_att, 2.0);
            light += light_att_factor * atenuare * (diffuse_light + specular_light);
        }
    }
    else
    {
        light += atenuare * (diffuse_light + specular_light);
    }
    
    vec3 color = object_color * light;

	//calculele componentelor difuze si speculare din modelul Phong de iluminare pentru lumina punctiforma.
	return color;

}





void main()
{
    

    // TODO(student): Write pixel out color
    // out_color = vec4(1);

    vec3 color1 = point_light_contribution(light_position, vec3(0, 0, 0));
    vec3 color2 = point_light_contribution(light_position_2, vec3(0, 0, 0));
	

    out_color = vec4(color1 + color2, 1.0);


}
