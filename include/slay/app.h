#pragma once
#include "slay/ui/types.h"
#include "slay/view.h"

#include <memory>
#include <string>

namespace slay {

struct AppConfig {
    std::string title;
    int width = 800;
    int height = 600;
    bool vsync = true;
};

class App {
  public:
    explicit App(const AppConfig& config);
    ~App();

    void run(View& view);
    bool init();
    void shutdown();

    FontId loadFont(const std::string& filepath);
    void setDefaultFont(FontId f);

  private:
    struct Impl;
    std::unique_ptr<Impl> m_impl;
};
} // namespace slay
