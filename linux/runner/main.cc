#include "graphics_environment.h"
#include "my_application.h"
#include "nvidia_graphics_workaround.h"
#include "system_unwinder.h"
#include "wayland_subsurface_workaround.h"

int main(int argc, char** argv) {
  use_system_unwinder(argv);
  const char* impeller = std::getenv("MORNYE_IMPELLER");
  if (impeller != nullptr && std::strcmp(impeller, "0") == 0) {
    configure_graphics("/sys/module/nvidia/version",
                       "/usr/share/glvnd/egl_vendor.d/50_mesa.json");
  }
  mornye::ApplyNvidiaGraphicsWorkaround();
  mornye::ApplyWaylandSubsurfaceWorkaround();
  g_autoptr(MyApplication) app = my_application_new();
  return g_application_run(G_APPLICATION(app), argc, argv);
}
