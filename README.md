# Underwater Village - المرحلة الثانية

## التشغيل (بدون تثبيت أي شيء)
المكتبات المستخدمة موجودة على الجهاز: GLFW وGLEW من حزمة nupengl.core في NuGet،
و stb_image.h من C:\vcpkg، وOpenGL من Windows SDK. بديل GLM هو src/MiniMath.h.

1. افتح UnderwaterVillage.sln
2. اختر Debug و x64
3. Build > Rebuild Solution ثم F5

على جهاز آخر عدّل المسارات في قسم LocalLibraries داخل ملف .vcxproj.

## التحكم
الفأرة: توجيه النظر. العجلة أو Z/X: تقريب. الأسهم أو WASD: حركة. Space / Left Ctrl: صعود ونزول. Shift: أسرع.
1 Free، 2 Orbit، 3 First Person، 4 Driver's Seat (فوق الهامور)، C للتبديل.
Tab: تحرير/التقاط الفأرة، Esc: تحرير، Q: خروج. M: كتم، - و =: الصوت، H: القائمة، F1: شبكي، R: إعادة.

## البنية
- src/Application : النافذة وحلقة الرسم والإدخال
- src/Camera, Shader, Texture, Mesh, MiniMath, Lighting, Environment
- Shaders/ و Textures/ (الخامات مولدة بالسكربت make_textures.py)

- المرحلة الثانية: Flora (المرجان والأعشاب)، Fish (الأسماك)، Bubble، وShaders/rays.frag
- Audio (XAudio2) و Hud (Display Lists). القناديل والقطاعات الأربعة. الأصوات مولدة برمجيا.

## حي الصدف
المفتاح 5 ينقلك إلى الحي. عند باب بيت الصدفة اضغط E (أو الزر الأيسر) لفتحه وإغلاقه. الصعود على الدرج يمينا بوضع First Person.
البيت الثالث يُحمّل من Models/house.obj (اقرأ Models/README.txt).
- مرآة عاكسة في غرفة النوم (Stencil Buffer)، وخندق سحيق خلف القاع الرملي.

## البيت الثالث
مودل Underwater Habitat Dome من Grab3D (CC0): https://grab3d.com/models/buildings/underwater-habitat-dome/ . بابه الدائري يفتح بالمفتاح E.
