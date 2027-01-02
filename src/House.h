#pragma once
#include "Flora.h"
#include "Model.h"

// حي الصدف: بيت الصدفة (بداخله)، بيت المنارة (خارجي)، وبيت من مودل جاهز
class Village {
public:
    Village();
    void update(float dt);
    void draw(const Shader& shader) const;        // الأجسام المعتمة
    void drawGlass(const Shader& shader) const;   // النوافذ الشفافة ترسم أخيرا

    void drawMirror(const Shader& shader, const mm::vec3& camera) const;  // انعكاس بواسطة Stencil
    bool hasModelHouse() const { return m_model.loaded(); }
    bool toggleDoor(const mm::vec3& player);     // أقرب باب ضمن المدى
    const char* doorPrompt(const mm::vec3& player) const;  // رسالة التفاعل أو nullptr
    void collide(mm::vec3& p, const mm::vec3& previous) const;
    float floorAt(const mm::vec3& eye) const;     // ارتفاع الأرضية داخل البيت (درج وطابقين)
    static bool insideHouse(const mm::vec3& p);  // داخل بيت الصدفة
    static mm::vec3 nearestHouse(const mm::vec3& p);

private:
    struct Box { mm::vec3 center, size, color; bool wood, solid, indoor; };
    void box(mm::vec3 c, mm::vec3 size, mm::vec3 color, bool wood, bool solid, bool indoor = true);
    void buildShellHouse();
    void buildLighthouse();

    // باب متحرك حول مفصلته
    struct Door {
        mm::vec3 position;            // موضع الباب في العالم لحساب القرب
        mm::mat4 hinge;               // تحويل المفصلة
        float width, height, thickness, swing;
        mm::vec3 color;
        bool open;
        float amount;                 // 0 مغلق، 1 مفتوح
        bool inModel = false;         // الباب جزء من المودل ويرسم معه
    };
    int nearestDoor(const mm::vec3& p) const;
    std::vector<Door> m_doors;        // 0: بيت الصدفة، 1: المنارة، 2: باب المودل
    struct Shape { std::unique_ptr<Mesh> mesh; const Texture* texture; mm::vec3 color; int material; bool indoor; };
    std::vector<Shape> m_shapes, m_glass;
    std::vector<Box> m_boxes, m_blocks;
    std::unique_ptr<Mesh> m_cube;
    std::unique_ptr<Texture> m_wood, m_plaster, m_brick, m_sand;
    Model m_model;
    mm::mat4 m_modelTransform;
    float m_modelRadius = 0;      // نصف قطر التصادم للبيت الثالث
};
