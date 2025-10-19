# ThreadPoolLite

**لغة:** [English](README.md) | [简体中文](README-zh.md) | [العربية](README-ar.md)

تنفيذ معقد للفئات المُدارة للخيوط (Thread Pool) باستخدام C++23 مشتق من [https://github.com/progschj/ThreadPool](https://github.com/progschj/ThreadPool).

## نظرة عامة

ThreadPoolLite هو تنفيذ خفيف الوزن وفعال للفئات المُدارة للخيوط (Thread Pool) مكتوب بلغة C++23. يوفر واجهة بسيطة لإدارة مجموعة من الخيوط العاملة التي يمكنها تنفيذ المهام بشكل غير متزامن. يستخدم هذا التنفيذ ميزات C++ الحديثة لتحسين الأداء والسلامة والاستخدامية.

## الميزات

- **متوافق مع C++23**：يستخدم أحدث ميزات C++23 مثل `std::jthread` و `std::move_only_function` و `std::expected`
- **إدارة موارد تلقائية**：تتم إعادة تعيين الخيوط العاملة تلقائيًا عند التدمير باستخدام `std::jthread`
- **إرسال مهمة آمنة بالنوع**：يدعم أي كائن قابل للإستدعاء مع إعادة التوجيه الكامل واستنتاج النوع
- **استرداد النتائج بناءً على Future**：تقوم المهام بإرجاع كائنات `std::future` لاسترداد النتائج بشكل غير متزامن
- **معالجة الأخطاء**：يستخدم `std::expected` للتعامل المناسب مع الأخطاء أثناء إرسال المهام
- **إيقاف عامل التطبيق بأسلوب سلس**：يدعم إيقاف عامل التطبيق الخاص بالفئات المُدارة للخيوط بشكل صحيح مع اكتمال المهام
- **أمان الخيوط**：جميع العمليات آمنة للخيوط مع مزامنة مناسبة

## الاستخدام

### مثال أساسي

```cpp
#include "ThreadPool.hpp"
#include <iostream>

int main() {
    // إنشاء مجموعة خيوط تحتوي على 4 خيوط عاملة
    ThreadPool pool(4);
    
    // إرسال مهمة والحصول على future
    auto result = pool.enqueue([](int value) { return value * 2; }, 42);
    
    // انتظار النتيجة وطباعتها
    if (result) {
        std::cout << "النتيجة: " << result->get() << std::endl;  // المخرجات: النتيجة: 84
    } else {
        std::cerr << "خطأ: " << result.error() << std::endl;
    }
    
    return 0;
}
```

### أمثلة متعددة المهام

```cpp
#include "ThreadPool.hpp"
#include <vector>
#include <future>

int main() {
    ThreadPool pool(8);  // إنشاء مجموعة تحتوي على 8 خيوط
    std::vector<std::future<int>> results;
    
    // إرسال مهام متعددة
    for (int i = 0; i < 10; ++i) {
        auto result = pool.enqueue([i]() {
            // محاكاة بعض العمل
            std::this_thread::sleep_for(std::chrono::seconds(1));
            return i * i;
        });
        
        if (result) {
            results.push_back(std::move(*result));
        }
    }
    
    // جمع النتائج
    for (auto& result : results) {
        std::cout << "النتيجة: " << result.get() << std::endl;
    }
    
    return 0;
}
```

## التطبيق الأساسي

### إدارة الخيوط

تدير مجموعة الخيوط مجموعة من الخيوط العاملة ( `std::jthread` ) التي تنتظر باستمرار المهام للتنفيذ. عندما يتم إرسال مهمة، يتم إضافتها إلى قائمة انتظار، ثم تتلقى إحدى الخيوط العاملة المهمة وتنفذها.

### قائمة انتظار المهام

تتم تخزين المهام في قائمة انتظار من نوع `std::move_only_function<void()>`، والتي تسمح بتخزين أي كائن قابل للإستدعاء يمكن نقله ولكن لا يمكن نسخه بشكل فعال.

### المزامنة

يستخدم التنفيذ قفلًا متبادلًا ( `std::mutex` ) وعند متغير الشرط ( `std::condition_variable_any` ) لضمان الوصول الآمن للخيوط إلى قائمة انتظار المهام وإعلام الخيوط العاملة عندما تتوفر مهام جديدة.

### إيقاف عامل التطبيق بأسلوب سلس

عند إيقاف تشغيل مجموعة الخيوط أو تدميرها، تقوم بإعلام جميع الخيوط العاملة وتنتظر حتى تكتمل مهامها الحالية قبل الخروج.

## المرجع التطبيقي

### فئة ThreadPool

#### البنائيات

```cpp
explicit ThreadPool(std::size_t thread_count = std::jthread::hardware_concurrency());
```
- **المعلمات**：`thread_count` - عدد الخيوط العاملة المراد إنشاؤها (بشكل افتراضي هو عدد خيوط الأجهزة)
- **الوصف**：إنشاء مجموعة خيوط جديدة مع عدد محدد من الخيوط العاملة

#### الطرق

```cpp
template <typename F, typename... Args>
auto enqueue(F&& f, Args&&... args) -> std::expected<std::future<std::invoke_result_t<F, Args...>>, std::string>;
```
- **المعلمات**：`f` - الكائن القابل للإستدعاء للتنفيذ، `args` - المدخلات المراد تمريرها إلى الكائن القابل للإستدعاء
- **القيمة المرجعة**：`std::expected` يحتوي إما على `std::future` للنتيجة المطلوبة أو رسالة خطأ
- **الوصف**：إرسال مهمة إلى مجموعة الخيوط للتنفيذ

```cpp
void shutdown();
```
- **الوصف**：بدء عملية إيقاف تشغيل مجموعة الخيوط، وإيقاف قبول المهام الجديدة وإعلام جميع الخيوط العاملة

#### البناء التدميري

```cpp
~ThreadPool();
```
- **الوصف**：تدمير مجموعة الخيوط، وتقوم تلقائيًا بเรียก `shutdown()` وجمع جميع الخيوط العاملة

## المتطلبات

- معالج متوافق مع C++23 (GCC 13+، Clang 16+، MSVC 2022+)
- مكتبة C++ القياسية مع دعم C++23

## أنظمة البناء

يدعم ThreadPoolLite أنظمة بناء متعددة للتكامل السهل مع المشاريع المختلفة.

### باستخدام Makefile

تحتوي المشروع على Makefile يدعم منصات macOS وLinux وWindows.

#### أوامر أساسية

```bash
# بناء المثال
make

# تثبيت المكتبة (الافتراضي: /usr/local/include/ThreadPoolLite)
make install

# تثبيت في موضع مخصص
make install PREFIX=/path/to/custom/location

# إلغاء التثبيت
make uninstall

# تنظيف ملفات البناء
make clean

# عرض معلومات المساعدة
make help
```

### باستخدام CMake

يوفر المشروع دعمًا لـ CMake للبناء والتكامل عبر الأنظمة الأساسية.

#### استخدام أساسي

```bash
# إنشاء الدليل المبنى والدخول إليه
mkdir build && cd build

# التهيئة (مع المثال اختياريًا)
cmake .. -DBUILD_EXAMPLE=ON

# البناء
cmake --build .

# التثبيت (الافتراضي: دليل الملفات المضمنة للنظام)
cmake --install .

# التثبيت في موضع مخصص
cmake --install . --prefix /path/to/custom/location
```

#### التكامل في مشروع CMake الخاص بك

```cmake
# العثور على الحزمة
find_package(ThreadPoolLite REQUIRED)

# الارتباط مع الهدف الخاص بك
target_link_libraries(your_target ThreadPoolLite::ThreadPoolLite)
```

### باستخدام xmake

xmake هو نظام بناء خفيف الوزن يدعم أيضًا التطوير عبر الأنظمة الأساسية.

#### أوامر أساسية

```bash
# بناء المكتبة
xmake

# بناء المثال
xmake build example

# تثبيت المكتبة (الافتراضي: /usr/local/include/ThreadPoolLite)
xmake install

# تثبيت في موضع مخصص
xmake install -o /path/to/custom/location

# إلغاء التثبيت
xmake uninstall
```

## الترخيص

هذا المشروع مشتق من [https://github.com/progschj/ThreadPool](https://github.com/progschj/ThreadPool) ويتم ترخيصه بموجب ترخيص MIT. لمزيد من التفاصيل، يرجى الرجوع إلى ملف [LICENSE](LICENSE) الموجود في جذر المشروع.