# KOS Loader – ERPO

**الحقوق:** QP ENO  
**السيرفر:** https://enginehost.org/connect  
**الإصدار:** 1.0.0  
**لغة البرمجة:** C++17  

---

## وصف المشروع

**KOS Loader - ERPO** هو نظام تحكم آلي (بوت) للعبة البلياردو على منصة Android.  
يقوم الهاك بتحليل وضع الطاولة وإيجاد أفضل ضربة ممكنة ثم تنفيذها تلقائياً بأسلوب يحاكي اللاعب البشري.

---

## المميزات

| الميزة | الوصف |
|---|---|
| 🎱 **AutoPlay** | تشغيل تلقائي كامل (بحث + تصويب + ضرب) |
| 🎯 **AutoAim** | تصويب آلي فقط (اللاعب يضرب يدوياً) |
| 🧠 **محاكاة بشرية** | حركات عشوائية وتأخيرات واقعية تجنباً للكشف |
| 🔄 **وضع السريع** | تنفيذ شبه فوري للضربات |
| 💥 **Bank Shots** | دعم الضربات بالكوشن (انعكاس) |
| 🎳 **Combo Shots** | دعم الضربات المتسلسلة |
| 🔵 **AutoSpin** | تطبيق تأثير الدوران (English) تلقائياً |
| 📌 **ترشيح الجيب** | النقر التلقائي على الجيب المطلوب |
| 🔫 **Break Shot** | ضربة الافتتاح المُحسَّنة |
| 🎮 **وضع 9-Ball** | دعم قواعد لعبة 9-ball |

---

## هيكل المشروع

```
Server_ERPO/
├── KOS_Loader.h          ← اللودر الرئيسي (اتصال + توثيق)
├── AutoPlay.h            ← تعريف كلاس AutoPlay وجميع الـ enums
├── AutoPlay.impl.h       ← التنفيذ الكامل لـ AutoPlay (لا تعدّل هذا الملف)
├── Prediction.h          ← محرك محاكاة الضربات
├── Utils.h               ← الأنواع والثوابت والدوال المساعدة
├── main.cpp              ← نقطة الدخول (desktop / CI)
├── CMakeLists.txt        ← إعدادات البناء
├── imgui/
│   └── imgui.h           ← stub بسيط لـ Dear ImGui
├── game/
│   └── GameManager.h     ← لعبة: Ball, Table, GameManager
└── mod/
    ├── ButtonClicker.h   ← وحدة النقر على الأزرار
    └── PowerSlider.h     ← وحدة سحب شريط القوة
```

---

## طريقة البناء

### المتطلبات
- CMake ≥ 3.16
- مترجم يدعم C++17 (GCC 8+، Clang 7+، MSVC 2019+)

### البناء على Linux / macOS

```bash
# استنسخ المشروع
git clone https://github.com/brlyn727-hash/Server_ERPO.git
cd Server_ERPO

# أنشئ مجلد البناء وابنِ المشروع
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build

# شغّل
./build/bin/KOSLoader
```

### البناء على Windows (MSVC)

```bat
cmake -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
build\bin\Release\KOSLoader.exe
```

### البناء للـ Android (NDK)

```bash
cmake -B build-android \
  -DCMAKE_TOOLCHAIN_FILE="$ANDROID_NDK/build/cmake/android.toolchain.cmake" \
  -DANDROID_ABI=arm64-v8a \
  -DANDROID_PLATFORM=android-21 \
  -DCMAKE_BUILD_TYPE=Release
cmake --build build-android
```

> **ملاحظة:** على Android يُحقن الكود داخل عملية اللعبة عبر Substrate/Dobby؛ ملف `main.cpp` هو فقط للبناء والاختبار على سطح المكتب.

---

## إعدادات AutoPlay

| الإعداد | الوصف | القيم |
|---|---|---|
| `bAutoPlaying` | تفعيل/إيقاف الـ AutoPlay | `true / false` |
| `automationSpeed` | سرعة التنفيذ | `SPEED_HUMAN / SPEED_FAST` |
| `playStyle` | أسلوب التصويب | `STYLE_INSTANT / STYLE_ANIMATED` |
| `currentMode` | وضع التشغيل | `MODE_AUTO_PLAY / MODE_AUTO_AIM` |
| `bAutoSpin` | تفعيل الدوران التلقائي | `true / false` |
| `spinPreset` | نوع الدوران | `SPIN_TOP/BOTTOM/LEFT/RIGHT/CENTER` |
| `bCushionShot` | الضربات بالكوشن | `true / false` |

---

## السيرفر

جميع الاتصالات تتم عبر:

```
https://enginehost.org/connect
```

الـ `KOSLoader` يرسل معرّف الجهاز ويستقبل رمز الجلسة (JWT) المطلوب لتشغيل الوحدات.

---

## الحقوق

© QP ENO – جميع الحقوق محفوظة.  
يُمنع إعادة توزيع هذا الكود أو استخدامه تجارياً بدون إذن صريح.
