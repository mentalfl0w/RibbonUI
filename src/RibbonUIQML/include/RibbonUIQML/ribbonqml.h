#pragma once

#include <QtCore/qglobal.h>

#ifndef RIBBONUI_API
#  ifdef RIBBONUI_BUILD_STATIC_LIB
#    define RIBBONUI_API
#  else // RIBBONUI_BUILD_STATIC_LIB
#if (QT_VERSION >= QT_VERSION_CHECK(6, 0, 0))
#    ifdef RIBBONUI_LIBRARY
#      define RIBBONUI_API Q_DECL_EXPORT
#    else // RIBBONUI_LIBRARY
#      define RIBBONUI_API Q_DECL_IMPORT
#    endif // RIBBONUI_LIBRARY
#else
#define RIBBONUI_API
#endif
#  endif // RIBBONUI_BUILD_STATIC_LIB
#endif // RIBBONUI_API

namespace RibbonUIQML {

// Call before creating the application to set the standalone Quick defaults.
RIBBONUI_API void initialize();
// Register the window integration for hosts that instantiate RibbonWindow.
RIBBONUI_API void registerWindowTypes();

} // namespace RibbonUIQML
