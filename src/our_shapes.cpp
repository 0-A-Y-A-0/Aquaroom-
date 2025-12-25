#include "our_shapes.hpp"

namespace Colors
{
    glm::vec3 darkBlue{0.239f, 0.514f, 0.878f};
    glm::vec3 lightBlue{0.475f, 0.745f,0.878f};
    glm::vec3 up{0.071f,0.106f,0.376f};
}

namespace Coordinates
{
    //hight 2 width 3 depth 2
    glm::vec3 A{ -2.0f, -2.0f,  3.0f };
    glm::vec3 B{ 2.0f, -2.0f,  3.0f };
    glm::vec3 C{ 2.0f,  2.0f,  3.0f };
    glm::vec3 D{ -2.0f,  2.0f,  3.0f };

    glm::vec3 E{ -2.0f, -2.0f, -3.0f };
    glm::vec3 F{ 2.0f, -2.0f, -3.0f };
    glm::vec3 G{ 2.0f,  2.0f, -3.0f };
    glm::vec3 H{ -2.0f,  2.0f, -3.0f };
}

namespace Shapes
{
    Example::BasicShape createWalls()
    {
        using namespace Colors;
        using namespace Coordinates;


        return Example::BasicShape({
            { A, lightBlue }, { B, lightBlue }, { C, lightBlue },
            { C, lightBlue }, { D, lightBlue }, { A, lightBlue },

            { E, lightBlue }, { H, lightBlue }, { F, lightBlue },
            { F, lightBlue }, { H, lightBlue }, { G, lightBlue },

            // up
            { C, up }, { G, up }, { D, up },
            { D, up }, { G, up }, { H, up },

            { D, darkBlue }, { H, darkBlue }, { A, darkBlue },
            { A, darkBlue }, { H, darkBlue }, { E, darkBlue },

            { B, darkBlue }, { F, darkBlue }, { C, darkBlue },
            { C, darkBlue }, { F, darkBlue }, { G, darkBlue },
            });
    }

    Example::TexturedShape createFloor() 
    {
        using namespace Colors;
        using namespace Coordinates;


        return Example::TexturedShape({
            { A, lightBlue, {0.0f, 0.0f} }, { E, lightBlue, {0.0f, 2.0f} }, { F, lightBlue, {2.0f, 2.0f} },
            { A, lightBlue, {0.0f, 0.0f} }, { F, lightBlue, {2.0f, 2.0f} }, { B, lightBlue, {2.0f, 0.0f} },
            });


    }
    //all painting are away 1.0f from the walls

    Example::TexturedShape createPainting1() 
    {
        using namespace Colors;

        glm::vec3 P1{ -105.0f, -70.0f, 209.0f };
        glm::vec3 P2{ 105.0f, -70.0f, 209.0f };
        glm::vec3 P3{ 105.0f,  70.0f, 209.0f };
        glm::vec3 P4{ -105.0f,  70.0f, 209.0f };

        return Example::TexturedShape({
            { P1, lightBlue, {0.0f, 0.0f} },
            { P2, lightBlue, {1.0f, 0.0f} },
            { P3, lightBlue, {1.0f, 1.0f} },
            { P3, lightBlue, {1.0f, 1.0f} },
            { P4, lightBlue, {0.0f, 1.0f} },
            { P1, lightBlue, {0.0f, 0.0f} },
        });

    }

    Example::TexturedShape createPainting2()
    {
        using namespace Colors;

        glm::vec3 P1{ -105.0f, -70.0f, -209.0f };
        glm::vec3 P2{ 105.0f, -70.0f, -209.0f };
        glm::vec3 P3{ 105.0f,  70.0f, -209.0f };
        glm::vec3 P4{ -105.0f,  70.0f, -209.0f };

        return Example::TexturedShape({
            { P1, lightBlue, {0.0f, 0.0f} },
            { P2, lightBlue, {1.0f, 0.0f} },
            { P3, lightBlue, {1.0f, 1.0f} },
            { P3, lightBlue, {1.0f, 1.0f} },
            { P4, lightBlue, {0.0f, 1.0f} },
            { P1, lightBlue, {0.0f, 0.0f} },
            });

    }

    Example::TexturedShape createPainting3()
    {
        using namespace Colors;

        glm::vec3 P1{ -139.0f, -70.0f,  105.0f };
        glm::vec3 P2{ -139.0f, -70.0f, -105.0f };
        glm::vec3 P3{ -139.0f,  70.0f, -105.0f };
        glm::vec3 P4{ -139.0f,  70.0f,  105.0f };


        return Example::TexturedShape({
            { P1, lightBlue, {0.0f, 0.0f} },
            { P2, lightBlue, {1.0f, 0.0f} },
            { P3, lightBlue, {1.0f, 1.0f} },
            { P3, lightBlue, {1.0f, 1.0f} },
            { P4, lightBlue, {0.0f, 1.0f} },
            { P1, lightBlue, {0.0f, 0.0f} },
            });

    }

    Example::TexturedShape createPainting4()
    {
        using namespace Colors;

        glm::vec3 P1{ 139.0f, -70.0f, -105.0f };
        glm::vec3 P2{ 139.0f, -70.0f,  105.0f };
        glm::vec3 P3{ 139.0f,  70.0f,  105.0f };
        glm::vec3 P4{ 139.0f,  70.0f, -105.0f };

        return Example::TexturedShape({
            { P1, lightBlue, {0.0f, 0.0f} },
            { P2, lightBlue, {1.0f, 0.0f} },
            { P3, lightBlue, {1.0f, 1.0f} },
            { P3, lightBlue, {1.0f, 1.0f} },
            { P4, lightBlue, {0.0f, 1.0f} },
            { P1, lightBlue, {0.0f, 0.0f} },
            });

    }

}
