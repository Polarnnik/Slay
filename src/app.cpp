#include "slay/app.h"

#include "layout/layout_engine.h"
#include "platform/platform.h"
#include "render/i_render.h"
#include "render/sdl_render.h"
#include "text/font_manager.h"

#include <SDL3/SDL.h>
#include <SDL3/SDL_filesystem.h>
#include <SDL3_ttf/SDL_ttf.h>

#include <algorithm>
#include <memory>
#include <new>

struct slay::App::Impl {
    explicit Impl(const AppConfig& config_) : config(config_) {}

    AppConfig config;
    Ui ui;
    std::unique_ptr<IRenderer> renderer;
    FontManager fontManager;
    LayoutEngine layout;
    Platform platform;
    bool sdlInitialized = false;
    bool ttfInitialized = false;
};

slay::App::App(const slay::AppConfig& config) : m_impl(std::make_unique<Impl>(config)) {}

bool slay::App::init() {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Failed to initialize SDL: %s", SDL_GetError());
        return false;
    }
    m_impl->sdlInitialized = true;

    if (!TTF_Init()) {
        SDL_Log("Failed to initialize SDL: %s", SDL_GetError());
        return false;
    }
    m_impl->ttfInitialized = true;

    if (!m_impl->platform.init(m_impl->config))
        return false;
    if (!m_impl->layout.init(m_impl->config.width, m_impl->config.height))
        return false;
    m_impl->layout.setFontManager(&m_impl->fontManager);

    m_impl->renderer = std::make_unique<SDLRenderer>(m_impl->platform.getWindow(),
                                                     m_impl->fontManager, m_impl->config.vsync);
    if (!m_impl->renderer->init())
        return false;
    return true;
}

slay::FontId slay::App::loadFont(const std::string& filepath) {
    std::string fullPath = SDL_GetBasePath() + filepath;
    return m_impl->fontManager.load(fullPath);
}

void slay::App::setDefaultFont(FontId f) {
    m_impl->ui.setDefaultFont(f);
}

void slay::App::run(View& view) {
    Impl& impl = *m_impl;
    Uint64 lastTime = SDL_GetTicksNS();

    while (!impl.platform.shouldQuit()) {
        Uint64 currentTime = SDL_GetTicksNS();
        float deltaTime = static_cast<float>(currentTime - lastTime) / 1'000'000'000.0f;
        lastTime = currentTime;
        deltaTime = std::min(deltaTime, 0.1f);

        impl.platform.pollEvents();
        if (impl.platform.isWindowResized()) {
            WindowSize size = impl.platform.getWindowSize();
            impl.layout.setWindowSize(size.width, size.height);
        }

        impl.ui.beginFrame();
        impl.layout.begin();
        try {
            if (Element* tree = view.render(impl.ui))
                tree->emit();
        } catch (const std::bad_alloc&) {
            SDL_Log("Frame arena exhausted, skipping frame");
        }
        RenderCommandArray command = impl.layout.end(deltaTime);

        impl.renderer->beginFrame();
        impl.renderer->render(command);
        impl.renderer->endFrame();
    }
    shutdown();
}

void slay::App::shutdown() {
    if (!m_impl)
        return;

    if (m_impl->renderer) {
        m_impl->renderer->shutdown();
        m_impl->renderer.reset();
    }
    m_impl->fontManager.clear();
    m_impl->platform.shutdown();

    if (m_impl->ttfInitialized) {
        TTF_Quit();
        m_impl->ttfInitialized = false;
    }
    if (m_impl->sdlInitialized) {
        SDL_Quit();
        m_impl->sdlInitialized = false;
    }
}

slay::App::~App() {
    shutdown();
}
