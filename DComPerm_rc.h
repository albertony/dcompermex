#pragma once

// Version-specific constants manually updated with new releases
#define VERSION_MAJOR 2
#define VERSION_MINOR 0
#define VERSION_PATCH 4
#define VERSION_BUILD 0
#define COPYRIGHT_YEARS "2026"

// Static and derived constants
#define COMPANY_NAME "Albertony"
#define COMPANY_WEB "github.com/albertony/dcompermex"
#define PRODUCT_NAME "DComPermEx"
#define APPLICATION_NAME "DComPermEx"
#define APPLICATION_FILENAME APPLICATION_NAME ".exe"
#define APPLICATION_DESCRIPTION "DCOM permission command line utility"
#define VERSION_COPYRIGHT "Copyright \xA9 " COPYRIGHT_YEARS " Albertony"
#ifdef _DEBUG
#define PRODUCT_VERSION_STRING_SUFFIX " (Debug)"
#else
#define PRODUCT_VERSION_STRING_SUFFIX
#endif
#define STRINGIZE_ARG(x) #x
#define STRINGIZE(x) STRINGIZE_ARG(x)
#define FILE_VERSION_STRING STRINGIZE(VERSION_MAJOR) "." STRINGIZE(VERSION_MINOR) "." STRINGIZE(VERSION_PATCH) "." STRINGIZE(VERSION_BUILD)
#define PRODUCT_VERSION_STRING STRINGIZE(VERSION_MAJOR) "." STRINGIZE(VERSION_MINOR) "." STRINGIZE(VERSION_PATCH) PRODUCT_VERSION_STRING_SUFFIX
