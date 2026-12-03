#include "camera.h"
#include "rtweekend.h"
#include "hittable.h"
#include "hittable_list.h"
#include "material.h"
#include "sphere.h"

//TODO: starting ch12

int main() {
    // world
    hittable_list world;

    auto material_ground = std::make_shared<lambertian>(colour(0.8, 0.8, 0.0));
    auto material_left   = std::make_shared<dielectric>(1.50);
    auto material_bubble = std::make_shared<dielectric>(1.0 / 1.50);
    auto material_center = std::make_shared<metal>(colour(0.8, 0.8, 0.8), 0.3);
    auto material_right  = std::make_shared<metal>(colour(0.8, 0.6, 0.2), 1.0);

    world.add(std::make_shared<sphere>(point3( 0.0, -100.5, -1.0), 100.0, material_ground));
    world.add(std::make_shared<sphere>(point3( 0.0,    0.0, -1.2),   0.5, material_center));
    world.add(std::make_shared<sphere>(point3(-1.0,    0.0, -1.0),   0.5, material_left));
    world.add(std::make_shared<sphere>(point3(-1.0,    0.0, -1.0),   0.4, material_bubble));
    world.add(std::make_shared<sphere>(point3( 1.0,    0.0, -1.0),   0.5, material_right));


    // camera
    camera camera;

    //camera.aspect_ratio = 16.0 / 9.0;
    camera.aspect_ratio = 4.0 / 3.0;
    camera.img_width = 400;
    camera.samples_per_pixel = 100;
    camera.max_depth = 100;

    camera.render(world);

    return 0;
}
