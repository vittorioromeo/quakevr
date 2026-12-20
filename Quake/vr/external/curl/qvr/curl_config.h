// curl_config.h for Quake VR's Windows build (README.md): Windows 10 and later, x64, clang-cl. Ours, not upstream's: what
// curl's own CMake writes for this compiler (HAVE_*, SIZEOF_*), then only what the engine's downloads use: HTTP and HTTPS,
// Windows' TLS (Schannel), the system's proxy variables, IPv4 and IPv6.

// ---- What the platform has ---------------------------------------------------------------------------------------

#define CURL_OS                            "Windows"
#define CURL_EXTERN_SYMBOL
#define HAVE_ATOMIC                        1
#define HAVE_BOOL_T                        1
#define HAVE_CLOSESOCKET                   1
#define HAVE_FCNTL_H                       1
#define HAVE_FREEADDRINFO                  1
#define HAVE_GETADDRINFO                   1
#define HAVE_GETADDRINFO_THREADSAFE        1
#define HAVE_GETHOSTNAME                   1
#define HAVE_GETPEERNAME                   1
#define HAVE_GETSOCKNAME                   1
#define HAVE_IOCTLSOCKET                   1
#define HAVE_IOCTLSOCKET_FIONBIO           1
#define HAVE_IO_H                          1
#define HAVE_LOCALE_H                      1
#define HAVE_RECV                          1
#define HAVE_SEND                          1
#define HAVE_SETLOCALE                     1
#define HAVE_SIGNAL                        1
#define HAVE_SOCKADDR_IN6_SIN6_SCOPE_ID    1
#define HAVE_SOCKET                        1
#define HAVE_STDATOMIC_H                   1
#define HAVE_STDBOOL_H                     1
#define HAVE_STRUCT_SOCKADDR_STORAGE       1
#define HAVE_STRUCT_TIMEVAL                1
#define HAVE_SYS_TYPES_H                   1
#define HAVE_SYS_UTIME_H                   1
#define HAVE_UTIME                         1
#define SIZEOF_INT                         4
#define SIZEOF_LONG                        4
#define SIZEOF_OFF_T                       4
#define SIZEOF_CURL_OFF_T                  8
#define SIZEOF_CURL_SOCKET_T               8
#define SIZEOF_SIZE_T                      8
#define SIZEOF_TIME_T                      8
#define ssize_t                            __int64

// ---- What is built in --------------------------------------------------------------------------------------------

#define USE_IPV6                           1
#define USE_RESOLV_THREADED                1 // (a name lookup must not block the transfer: the player can cancel it)
#define USE_WINDOWS_SSPI                   1
#define USE_SCHANNEL                       1 // (Windows' TLS and its certificate store: no bundle to ship or keep current)

// ---- What is left out --------------------------------------------------------------------------------------------

// Every protocol but HTTP and HTTPS.
#define CURL_DISABLE_DICT                  1
#define CURL_DISABLE_FILE                  1
#define CURL_DISABLE_FTP                   1
#define CURL_DISABLE_GOPHER                1
#define CURL_DISABLE_IMAP                  1
#define CURL_DISABLE_IPFS                  1
#define CURL_DISABLE_LDAP                  1
#define CURL_DISABLE_LDAPS                 1
#define CURL_DISABLE_MQTT                  1
#define CURL_DISABLE_POP3                  1
#define CURL_DISABLE_RTSP                  1
#define CURL_DISABLE_SMTP                  1
#define CURL_DISABLE_TELNET                1
#define CURL_DISABLE_TFTP                  1
#define CURL_DISABLE_WEBSOCKETS            1
// Logins (the engine has none; Basic stays, for a proxy that asks for it) and what else its transfers never ask for.
#define CURL_DISABLE_AWS                   1
#define CURL_DISABLE_BEARER_AUTH           1
#define CURL_DISABLE_DIGEST_AUTH           1
#define CURL_DISABLE_HTTPSIG               1
#define CURL_DISABLE_KERBEROS_AUTH         1
#define CURL_DISABLE_NEGOTIATE_AUTH        1
#define CURL_DISABLE_NETRC                 1
#define CURL_DISABLE_ALTSVC                1
#define CURL_DISABLE_COOKIES               1
#define CURL_DISABLE_DOH                   1
#define CURL_DISABLE_FORM_API              1
#define CURL_DISABLE_GETOPTIONS            1
#define CURL_DISABLE_HEADERS_API           1
#define CURL_DISABLE_HSTS                  1
#define CURL_DISABLE_LIBCURL_OPTION        1
#define CURL_DISABLE_MIME                  1
#define CURL_DISABLE_PROGRESS_METER        1
