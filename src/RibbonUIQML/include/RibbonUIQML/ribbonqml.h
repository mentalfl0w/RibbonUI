#pragma once

#include <QtCore/qglobal.h>

#ifndef RIBBONUI_API
#  ifdef RIBBONUI_BUILD_STATIC_LIB
#    define RIBBONUI_API
#  elif defined(RIBBONUI_LIBRARY)
#    define RIBBONUI_API Q_DECL_EXPORT
#  else
#    define RIBBONUI_API Q_DECL_IMPORT
#  endif
#endif

namespace RibbonUIQML {

// Call before creating the application to set the standalone Quick defaults.
RIBBONUI_API void initialize();
// Register the window integration for hosts that instantiate RibbonWindow.
RIBBONUI_API void registerWindowTypes();

} // namespace RibbonUIQML
