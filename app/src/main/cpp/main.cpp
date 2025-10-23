// dear imgui: standalone example application for Android + OpenGL ES 3

// Learn about Dear ImGui:
// - FAQ                  https://dearimgui.com/faq
// - Getting Started      https://dearimgui.com/getting-started
// - Documentation        https://dearimgui.com/docs (same as your local docs/ folder).
// - Introduction, links and more at the top of imgui.cpp

#include "imgui.h"
#include "imgui_internal.h"
#include "imgui_impl_android.h"
#include "imgui_impl_opengl3.h"
#include <android/log.h>
#include <android_native_app_glue.h>
#include <android/asset_manager.h>
#include <EGL/egl.h>
#include <GLES3/gl3.h>
#include <string>

// Data
static EGLDisplay           g_EglDisplay = EGL_NO_DISPLAY;
static EGLSurface           g_EglSurface = EGL_NO_SURFACE;
static EGLContext           g_EglContext = EGL_NO_CONTEXT;
static struct android_app*  g_App = nullptr;
static bool                 g_Initialized = false;
static char                 g_LogTag[] = "ImGuiExample";
static std::string          g_IniFilename = "";

// Forward declarations of helper functions
static void Init(struct android_app* app);
static void Shutdown();
static void MainLoopStep();
static int ShowSoftKeyboardInput();
static int PollUnicodeChars();
static int GetAssetData(const char* filename, void** out_data);

// Main code
static void handleAppCmd(struct android_app* app, int32_t appCmd)
{
    switch (appCmd)
    {
        case APP_CMD_SAVE_STATE:
            break;
        case APP_CMD_INIT_WINDOW:
            Init(app);
            break;
        case APP_CMD_TERM_WINDOW:
            Shutdown();
            break;
        case APP_CMD_GAINED_FOCUS:
        case APP_CMD_LOST_FOCUS:
            break;
    }
}

static int32_t handleInputEvent(struct android_app* app, AInputEvent* inputEvent)
{
    return ImGui_ImplAndroid_HandleInputEvent(inputEvent);
}

void android_main(struct android_app* app)
{
    app->onAppCmd = handleAppCmd;
    app->onInputEvent = handleInputEvent;

    while (true)
    {
        int out_events;
        struct android_poll_source* out_data;

        // Poll all events. If the app is not visible, this loop blocks until g_Initialized == true.
        while (ALooper_pollOnce(g_Initialized ? 0 : -1, nullptr, &out_events, (void**)&out_data) >= 0)
        {
            // Process one event
            if (out_data != nullptr)
                out_data->process(app, out_data);

            // Exit the app by returning from within the infinite loop
            if (app->destroyRequested != 0)
            {
                // shutdown() should have been called already while processing the
                // app command APP_CMD_TERM_WINDOW. But we play save here
                if (!g_Initialized)
                    Shutdown();

                return;
            }
        }

        // Initiate a new frame
        MainLoopStep();
    }
}

void SetupMyTheme()
{
    ImGuiStyle& style = ImGui::GetStyle();
    style.ScaleAllSizes(3.0f);
    style.WindowRounding = 8.0f;
    style.FrameRounding  = 8.0f;

    ImVec4* colors = style.Colors;
    colors[ImGuiCol_WindowBg]        = ImVec4(0.1f, 0.1f, 0.1f, 1.0f);
    colors[ImGuiCol_Text]            = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
    colors[ImGuiCol_Button]          = ImVec4(0.2f, 0.5f, 0.9f, 1.0f);
    colors[ImGuiCol_ButtonHovered]   = ImVec4(0.3f, 0.6f, 1.0f, 1.0f);
    colors[ImGuiCol_ButtonActive]    = ImVec4(0.1f, 0.4f, 0.8f, 1.0f);
    colors[ImGuiCol_Header]          = ImVec4(0.3f, 0.5f, 0.9f, 1.0f);
    colors[ImGuiCol_HeaderHovered]   = ImVec4(0.4f, 0.6f, 1.0f, 1.0f);
    colors[ImGuiCol_HeaderActive]    = ImVec4(0.2f, 0.4f, 0.8f, 1.0f);
}

void Init(struct android_app* app)
{
    if (g_Initialized)
        return;

    g_App = app;
    ANativeWindow_acquire(g_App->window);

    // Initialize EGL
    // This is mostly boilerplate code for EGL...
    {
        g_EglDisplay = eglGetDisplay(EGL_DEFAULT_DISPLAY);
        if (g_EglDisplay == EGL_NO_DISPLAY)
            __android_log_print(ANDROID_LOG_ERROR, g_LogTag, "%s", "eglGetDisplay(EGL_DEFAULT_DISPLAY) returned EGL_NO_DISPLAY");

        if (eglInitialize(g_EglDisplay, 0, 0) != EGL_TRUE)
            __android_log_print(ANDROID_LOG_ERROR, g_LogTag, "%s", "eglInitialize() returned with an error");

        const EGLint egl_attributes[] = { EGL_BLUE_SIZE, 8, EGL_GREEN_SIZE, 8, EGL_RED_SIZE, 8, EGL_DEPTH_SIZE, 24, EGL_SURFACE_TYPE, EGL_WINDOW_BIT, EGL_NONE };
        EGLint num_configs = 0;
        if (eglChooseConfig(g_EglDisplay, egl_attributes, nullptr, 0, &num_configs) != EGL_TRUE)
            __android_log_print(ANDROID_LOG_ERROR, g_LogTag, "%s", "eglChooseConfig() returned with an error");
        if (num_configs == 0)
            __android_log_print(ANDROID_LOG_ERROR, g_LogTag, "%s", "eglChooseConfig() returned 0 matching config");

        // Get the first matching config
        EGLConfig egl_config;
        eglChooseConfig(g_EglDisplay, egl_attributes, &egl_config, 1, &num_configs);
        EGLint egl_format;
        eglGetConfigAttrib(g_EglDisplay, egl_config, EGL_NATIVE_VISUAL_ID, &egl_format);
        ANativeWindow_setBuffersGeometry(g_App->window, 0, 0, egl_format);

        const EGLint egl_context_attributes[] = { EGL_CONTEXT_CLIENT_VERSION, 3, EGL_NONE };
        g_EglContext = eglCreateContext(g_EglDisplay, egl_config, EGL_NO_CONTEXT, egl_context_attributes);

        if (g_EglContext == EGL_NO_CONTEXT)
            __android_log_print(ANDROID_LOG_ERROR, g_LogTag, "%s", "eglCreateContext() returned EGL_NO_CONTEXT");

        g_EglSurface = eglCreateWindowSurface(g_EglDisplay, egl_config, g_App->window, nullptr);
        eglMakeCurrent(g_EglDisplay, g_EglSurface, g_EglSurface, g_EglContext);
    }

    // Setup Dear ImGui context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();

    // Redirect loading/saving of .ini file to our location.
    // Make sure 'g_IniFilename' persists while we use Dear ImGui.
    g_IniFilename = std::string(app->activity->internalDataPath) + "/imgui.ini";
    io.IniFilename = g_IniFilename.c_str();;

    // Setup Dear ImGui style
    ImGui::StyleColorsDark();
    //ImGui::StyleColorsLight();

    // Setup Platform/Renderer backends
    ImGui_ImplAndroid_Init(g_App->window);
    ImGui_ImplOpenGL3_Init("#version 300 es");

    // Load Fonts
    // - If no fonts are loaded, dear imgui will use the default font. You can also load multiple fonts and use ImGui::PushFont()/PopFont() to select them.
    // - If the file cannot be loaded, the function will return a nullptr. Please handle those errors in your application (e.g. use an assertion, or display an error and quit).
    // - Read 'docs/FONTS.md' for more instructions and details. If you like the default font but want it to scale better, consider using the 'ProggyVector' from the same author!
    // - Remember that in C/C++ if you want to include a backslash \ in a string literal you need to write a double backslash \\ !
    // - Android: The TTF files have to be placed into the assets/ directory (android/app/src/main/assets), we use our GetAssetData() helper to retrieve them.

    // We load the default font with increased size to improve readability on many devices with "high" DPI.
    // FIXME: Put some effort into DPI awareness.
    // Important: when calling AddFontFromMemoryTTF(), ownership of font_data is transferred by Dear ImGui by default (deleted is handled by Dear ImGui), unless we set FontDataOwnedByAtlas=false in ImFontConfig
    ImFontConfig font_cfg;
    font_cfg.SizePixels = 22.0f;
    io.Fonts->AddFontDefault(&font_cfg);
    void* font_data;
    int font_data_size;
    ImFont* font;
    //font_data_size = GetAssetData("segoeui.ttf", &font_data);
    //font = io.Fonts->AddFontFromMemoryTTF(font_data, font_data_size, 16.0f);
    //IM_ASSERT(font != nullptr);
    //font_data_size = GetAssetData("DroidSans.ttf", &font_data);
    //font = io.Fonts->AddFontFromMemoryTTF(font_data, font_data_size, 16.0f);
    //IM_ASSERT(font != nullptr);
    font_data_size = GetAssetData("Roboto-Medium.ttf", &font_data);
    font = io.Fonts->AddFontFromMemoryTTF(font_data, font_data_size, 24.0f);
    IM_ASSERT(font != nullptr);
    //font_data_size = GetAssetData("Cousine-Regular.ttf", &font_data);
    //font = io.Fonts->AddFontFromMemoryTTF(font_data, font_data_size, 15.0f);
    //IM_ASSERT(font != nullptr);
    //font_data_size = GetAssetData("ArialUni.ttf", &font_data);
    //font = io.Fonts->AddFontFromMemoryTTF(font_data, font_data_size, 18.0f);
    //IM_ASSERT(font != nullptr);
    io.FontDefault = font;
    // Arbitrary scale-up
    // FIXME: Put some effort into DPI awareness
    SetupMyTheme();

    g_Initialized = true;
}

void Avatar(bool* show_menu_hack)
{
    static ImVec2 avatar_pos = ImVec2(200, 200);
    ImVec2 avatar_size = ImVec2(100, 100);

    ImVec2 display_size = ImGui::GetIO().DisplaySize;

//    ImGui::SetNextWindowPos(avatar_pos);
//    ImGui::SetNextWindowSize(avatar_size);
    float radius = 50.0f;
    ImDrawList* draw_list = ImGui::GetBackgroundDrawList();
    ImGuiIO& io = ImGui::GetIO();

    ImVec2 mouse = io.MousePos;
    ImVec2 diff(mouse.x - avatar_pos.x, mouse.y - avatar_pos.y);
    float dist2 = diff.x * diff.x + diff.y * diff.y; // ✅ Thay cho ImLengthSqr
    bool hovered = (dist2 <= radius * radius);

    static bool dragging = false;
    static bool click_started_inside = false;
    static ImVec2 drag_start_pos;

    // Khi nhấn chuột xuống trong avatar
    if (ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
        if (hovered) {
            dragging = true;
            click_started_inside = true;
            drag_start_pos = mouse;
        }
    }

    // Khi đang kéo chuột
    if (dragging && ImGui::IsMouseDown(ImGuiMouseButton_Left)) {
        ImVec2 drag_delta = ImVec2(mouse.x - drag_start_pos.x, mouse.y - drag_start_pos.y);
        if (fabsf(drag_delta.x) > 2.0f || fabsf(drag_delta.y) > 2.0f) {
            avatar_pos.x += io.MouseDelta.x;
            avatar_pos.y += io.MouseDelta.y;
            click_started_inside = false; // nếu di chuyển thì không mở menu
        }
    }

    // Giới hạn trong màn hình
    avatar_pos.x = ImClamp(avatar_pos.x, 0.0f, display_size.x - avatar_size.x);
    avatar_pos.y = ImClamp(avatar_pos.y, 0.0f, display_size.y - avatar_size.y);

    // Khi nhả chuột
    if (ImGui::IsMouseReleased(ImGuiMouseButton_Left)) {
        if (hovered && click_started_inside) {
            *show_menu_hack = !*show_menu_hack; // mở/tắt menu khi click (không kéo)
        }
        dragging = false;
        click_started_inside = false;
    }

    // Vẽ avatar
    ImU32 fill_color = IM_COL32(255, 160, 0, 255);
    ImU32 border_color = IM_COL32(255, 255, 255, 255);

    draw_list->AddCircleFilled(avatar_pos, radius, fill_color, 64);
    draw_list->AddCircle(avatar_pos, radius, border_color, 64, 3.0f);

    // Vẽ chữ giữa avatar
    const char* text = "Avatar";
    ImVec2 text_size = ImGui::CalcTextSize(text);
    draw_list->AddText(
            ImVec2(avatar_pos.x - text_size.x * 0.5f, avatar_pos.y - text_size.y * 0.5f),
            IM_COL32(255, 255, 255, 255),
            text
    );
}



void MenuHack(bool* show_demo_window, bool* show_another_window, bool* show_menu_hack)
{
    static float f = 0.0f;
    static int counter = 0;
    ImGuiIO& io = ImGui::GetIO();
    const char* buttons[] = { "Chung", "MAP", "Côn Trùng", "Câu Cá", "Thu Thập", "Sự Kiện", "Mini Game", "Cài Đặt" };
    int button_count = IM_ARRAYSIZE(buttons);

    // 🔹 Bắt đầu vẽ cửa sổ
    ImGui::Begin("Tập tành hack game", show_menu_hack);

    // 🔹 Lấy draw list và vùng cửa sổ
    ImDrawList* draw_list = ImGui::GetWindowDrawList();
    ImVec2 win_pos = ImGui::GetWindowPos();
    ImVec2 win_size = ImGui::GetWindowSize();

    // 🔹 Gradient từ trên xuống dưới
    ImU32 top_color = IM_COL32(40, 80, 200, 255);   // Xanh dương
    ImU32 bottom_color = IM_COL32(120, 60, 180, 255); // Tím nhạt

    draw_list->AddRectFilledMultiColor(
            win_pos,
            ImVec2(win_pos.x + win_size.x, win_pos.y + win_size.y),
            top_color, top_color, bottom_color, bottom_color
    );

    // 🔹 Tạo 1 lớp bán trong suốt để dễ đọc chữ (tùy chọn)
    draw_list->AddRectFilled(
            win_pos,
            ImVec2(win_pos.x + win_size.x, win_pos.y + win_size.y),
            IM_COL32(0, 0, 0, 80), // đen mờ
            8.0f // radius
    );

    // 🔹 Đặt lại cursor sau khi vẽ (tránh đè UI)
    ImGui::SetCursorPos(ImVec2(10, 30));
    ImGui::Dummy(ImVec2(0.0f, 20.0f));
    // 🔹 Vẽ nội dung menu

    // Tạo vùng cuộn ngang cho hàng nút
    // Lấy kích thước vùng hiển thị
    float child_height = 60.0f;
    float arrow_btn_width = 40.0f;
    float spacing = 8.0f;
    float scroll_speed = 20.0f;

    // Nút "←" bên trái
    if (ImGui::ArrowButton("##left", ImGuiDir_Left))
    {
        ImGuiContext& g = *ImGui::GetCurrentContext();
        ImGuiWindow* child = g.CurrentWindow;
        child->Scroll.x -= scroll_speed;
    }

    ImGui::SameLine(0.0f, 4.0f);

    // Tạo vùng chứa hàng nút (ẩn thanh cuộn)
    ImVec2 child_size(ImGui::GetContentRegionAvail().x - arrow_btn_width * 2, child_height);
    ImGui::BeginChild("ButtonRow", child_size, false, ImGuiWindowFlags_NoScrollbar);

    for (int i = 0; i < button_count; i++)
    {
        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 8.0f); // radius nút
        if (ImGui::Button(buttons[i])) {
            // xử lý khi bấm nút
        }
        ImGui::PopStyleVar();

        if (i < button_count - 1)
            ImGui::SameLine(0.0f, 8.0f); // cách nhau 8px
    }
    ImGui::EndChild();

    ImGui::Spacing();
    ImGui::Text("This is some useful text.");
    ImGui::Checkbox("Demo Window", show_demo_window);
    ImGui::Checkbox("Another Window", show_another_window);
    ImGui::SliderFloat("float", &f, 0.0f, 1.0f);

    static ImVec4 clear_color = ImVec4(0.45f, 0.55f, 0.60f, 1.00f);
    ImGui::ColorEdit3("clear color", (float*)&clear_color);

    if (ImGui::Button("Button"))
        counter++;
    ImGui::SameLine();
    ImGui::Text("counter = %d", counter);

    ImGui::Text("Application average %.3f ms/frame (%.1f FPS)",
                1000.0f / io.Framerate, io.Framerate);

    ImGui::End();
}

void MainLoopStep()
{
    ImGuiIO& io = ImGui::GetIO();
    if (g_EglDisplay == EGL_NO_DISPLAY)
        return;

    // Our state
    // (we use static, which essentially makes the variable globals, as a convenience to keep the example code easy to follow)
    static bool show_demo_window = false;
    static bool show_menu_hack = false;
    static bool show_another_window = false;
    static ImVec4 clear_color = ImVec4(0.45f, 0.55f, 0.60f, 1.00f);


    // Poll Unicode characters via JNI
    // FIXME: do not call this every frame because of JNI overhead
//    PollUnicodeChars();

    // Open on-screen (soft) input if requested by Dear ImGui
    static bool WantTextInputLast = false;
//    if (io.WantTextInput && !WantTextInputLast)
//        ShowSoftKeyboardInput();
    WantTextInputLast = io.WantTextInput;

    // Start the Dear ImGui frame
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplAndroid_NewFrame();
    ImGui::NewFrame();

    if (!show_menu_hack)
        Avatar(&show_menu_hack);

    // 1. Show the big demo window (Most of the sample code is in ImGui::ShowDemoWindow()! You can browse its code to learn more about Dear ImGui!).
    if (show_demo_window)
        ImGui::ShowDemoWindow(&show_demo_window);

    // 2. Show a simple window that we create ourselves. We use a Begin/End pair to create a named window.
    if (show_menu_hack)
    {
        MenuHack(&show_demo_window, &show_another_window, &show_menu_hack);
    }

    // 3. Show another simple window.
    if (show_another_window)
    {
        ImGui::Begin("Another Window", &show_another_window);   // Pass a pointer to our bool variable (the window will have a closing button that will clear the bool when clicked)
        ImGui::Text("Hello from another window!");
        if (ImGui::Button("Close Me"))
            show_another_window = false;
        ImGui::End();
    }

    // Rendering
    ImGui::Render();
    glViewport(0, 0, (int)io.DisplaySize.x, (int)io.DisplaySize.y);
    glClearColor(clear_color.x * clear_color.w, clear_color.y * clear_color.w, clear_color.z * clear_color.w, clear_color.w);
    glClear(GL_COLOR_BUFFER_BIT);
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    eglSwapBuffers(g_EglDisplay, g_EglSurface);
}

void Shutdown()
{
    if (!g_Initialized)
        return;

    // Cleanup
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplAndroid_Shutdown();
    ImGui::DestroyContext();

    if (g_EglDisplay != EGL_NO_DISPLAY)
    {
        eglMakeCurrent(g_EglDisplay, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);

        if (g_EglContext != EGL_NO_CONTEXT)
            eglDestroyContext(g_EglDisplay, g_EglContext);

        if (g_EglSurface != EGL_NO_SURFACE)
            eglDestroySurface(g_EglDisplay, g_EglSurface);

        eglTerminate(g_EglDisplay);
    }

    g_EglDisplay = EGL_NO_DISPLAY;
    g_EglContext = EGL_NO_CONTEXT;
    g_EglSurface = EGL_NO_SURFACE;
    ANativeWindow_release(g_App->window);

    g_Initialized = false;
}

// Helper functions

// Unfortunately, there is no way to show the on-screen input from native code.
// Therefore, we call ShowSoftKeyboardInput() of the main activity implemented in MainActivity.kt via JNI.
static int ShowSoftKeyboardInput()
{
    JavaVM* java_vm = g_App->activity->vm;
    JNIEnv* java_env = nullptr;

    jint jni_return = java_vm->GetEnv((void**)&java_env, JNI_VERSION_1_6);
    if (jni_return == JNI_ERR)
        return -1;

    jni_return = java_vm->AttachCurrentThread(&java_env, nullptr);
    if (jni_return != JNI_OK)
        return -2;

    jclass native_activity_clazz = java_env->GetObjectClass(g_App->activity->clazz);
    if (native_activity_clazz == nullptr)
        return -3;

    jmethodID method_id = java_env->GetMethodID(native_activity_clazz, "showSoftInput", "()V");
    if (method_id == nullptr)
        return -4;

    java_env->CallVoidMethod(g_App->activity->clazz, method_id);

    jni_return = java_vm->DetachCurrentThread();
    if (jni_return != JNI_OK)
        return -5;

    return 0;
}

// Unfortunately, the native KeyEvent implementation has no getUnicodeChar() function.
// Therefore, we implement the processing of KeyEvents in MainActivity.kt and poll
// the resulting Unicode characters here via JNI and send them to Dear ImGui.
static int PollUnicodeChars()
{
    JavaVM* java_vm = g_App->activity->vm;
    JNIEnv* java_env = nullptr;

    jint jni_return = java_vm->GetEnv((void**)&java_env, JNI_VERSION_1_6);
    if (jni_return == JNI_ERR)
        return -1;

    jni_return = java_vm->AttachCurrentThread(&java_env, nullptr);
    if (jni_return != JNI_OK)
        return -2;

    jclass native_activity_clazz = java_env->GetObjectClass(g_App->activity->clazz);
    if (native_activity_clazz == nullptr)
        return -3;

    jmethodID method_id = java_env->GetMethodID(native_activity_clazz, "pollUnicodeChar", "()I");
    if (method_id == nullptr)
        return -4;

    // Send the actual characters to Dear ImGui
    ImGuiIO& io = ImGui::GetIO();
    jint unicode_character;
    while ((unicode_character = java_env->CallIntMethod(g_App->activity->clazz, method_id)) != 0)
        io.AddInputCharacter(unicode_character);

    jni_return = java_vm->DetachCurrentThread();
    if (jni_return != JNI_OK)
        return -5;

    return 0;
}

// Helper to retrieve data placed into the assets/ directory (android/app/src/main/assets)
static int GetAssetData(const char* filename, void** outData)
{
    int num_bytes = 0;
    AAsset* asset_descriptor = AAssetManager_open(g_App->activity->assetManager, filename, AASSET_MODE_BUFFER);
    if (asset_descriptor)
    {
        num_bytes = AAsset_getLength(asset_descriptor);
        *outData = IM_ALLOC(num_bytes);
        int64_t num_bytes_read = AAsset_read(asset_descriptor, *outData, num_bytes);
        AAsset_close(asset_descriptor);
        IM_ASSERT(num_bytes_read == num_bytes);
    }
    return num_bytes;
}