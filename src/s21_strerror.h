#ifndef S21_STRERROR
#define S21_STRERROR

#ifdef __APPLE__
#define max_error 106
#define ERROR_MESSAGES                                                         \
  {                                                                            \
    [0] = "Undefined error: 0", [1] = "Operation not permitted",               \
    [2] = "No such file or directory", [3] = "No such process",                \
    [4] = "Interrupted system call", [5] = "Input/output error",               \
    [6] = "Device not configured", [7] = "Argument list too long",             \
    [8] = "Exec format error", [9] = "Bad file descriptor",                    \
    [10] = "No child processes", [11] = "Resource deadlock avoided",           \
    [12] = "Cannot allocate memory", [13] = "Permission denied",               \
    [14] = "Bad address", [15] = "Block device required",                      \
    [16] = "Device / Resource busy", [17] = "File exists",                     \
    [18] = "Cross-device link", [19] = "Operation not supported by device",    \
    [20] = "Not a directory", [21] = "Is a directory",                         \
    [22] = "Invalid argument", [23] = "Too many open files in system",         \
    [24] = "Too many open files", [25] = "Inappropriate ioctl for device",     \
    [26] = "Text file busy", [27] = "File too large",                          \
    [28] = "No space left on device", [29] = "Illegal seek",                   \
    [30] = "Read-only file system", [31] = "Too many links",                   \
    [32] = "Broken pipe", [33] = "Numerical argument out of domain",           \
    [34] = "Result too large", [35] = "Resource temporarily unavailable",      \
    [36] = "Operation now in progress",                                        \
    [37] = "Operation already in progress",                                    \
    [38] = "Socket operation on non-socket",                                   \
    [39] = "Destination address required", [40] = "Message too long",          \
    [41] = "Protocol wrong type for socket", [42] = "Protocol not available",  \
    [43] = "Protocol not supported", [44] = "Socket type not supported",       \
    [45] = "Operation not supported", [46] = "Protocol family not supported",  \
    [47] = "Address family not supported by protocol family",                  \
    [48] = "Address already in use", [49] = "Can't assign requested address",  \
    [50] = "Network is down", [51] = "Network is unreachable",                 \
    [52] = "Network dropped connection on reset",                              \
    [53] = "Software caused connection abort",                                 \
    [54] = "Connection reset by peer", [55] = "No buffer space available",     \
    [56] = "Socket is already connected", [57] = "Socket is not connected",    \
    [58] = "Can't send after socket shutdown",                                 \
    [59] = "Too many references: can't splice", [60] = "Operation timed out",  \
    [61] = "Connection refused", [62] = "Too many levels of symbolic links",   \
    [63] = "File name too long", [64] = "Host is down",                        \
    [65] = "No route to host", [66] = "Directory not empty",                   \
    [67] = "Too many processes", [68] = "Too many users",                      \
    [69] = "Disc quota exceeded", [70] = "Stale NFS file handle",              \
    [71] = "Too many levels of remote in path", [72] = "RPC struct is bad",    \
    [73] = "RPC version wrong", [74] = "RPC prog. not avail",                  \
    [75] = "Program version wrong", [76] = "Bad procedure for program",        \
    [77] = "No locks available", [78] = "Function not implemented",            \
    [79] = "Inappropriate file type or format", [80] = "Authentication error", \
    [81] = "Need authenticator", [82] = "Device power is off",                 \
    [83] = "Device error", [84] = "Value too large to be stored in data type", \
    [85] = "Bad executable (or shared library)",                               \
    [86] = "Bad CPU type in executable",                                       \
    [87] = "Shared library version mismatch", [88] = "Malformed Mach-o file",  \
    [89] = "Operation canceled", [90] = "Identifier removed",                  \
    [91] = "No message of desired type", [92] = "Illegal byte sequence",       \
    [93] = "Attribute not found", [94] = "Bad message", [95] = "Reserved",     \
    [96] = "No message available on STREAM", [97] = "Reserved",                \
    [98] = "No STREAM resources", [99] = "Not a STREAM",                       \
    [100] = "Protocol error", [101] = "STREAM ioctl timeout",                  \
    [102] = "Operation not supported on socket",                               \
    [103] = "No such policy registered", [104] = "State not recoverable",      \
    [105] = "Previous owner died", [106] = "Interface output queue is full"    \
  }
#elif __linux__
#define max_error 131
#define ERROR_MESSAGES                                                         \
  {                                                                            \
    [0] = "Success", [1] = "Operation not permitted",                          \
    [2] = "No such file or directory", [3] = "No such process",                \
    [4] = "Interrupted system call", [5] = "Input/output error",               \
    [6] = "No such device or address", [7] = "Argument list too long",         \
    [8] = "Exec format error", [9] = "Bad file descriptor",                    \
    [10] = "No child processes", [11] = "Resource temporarily unavailable",    \
    [12] = "Cannot allocate memory", [13] = "Permission denied",               \
    [14] = "Bad address", [15] = "Block device required",                      \
    [16] = "Device or resource busy", [17] = "File exists",                    \
    [18] = "Invalid cross-device link", [19] = "No such device",               \
    [20] = "Not a directory", [21] = "Is a directory",                         \
    [22] = "Invalid argument", [23] = "Too many open files in system",         \
    [24] = "Too many open files", [25] = "Inappropriate ioctl for device",     \
    [26] = "Text file busy", [27] = "File too large",                          \
    [28] = "No space left on device", [29] = "Illegal seek",                   \
    [30] = "Read-only file system", [31] = "Too many links",                   \
    [32] = "Broken pipe", [33] = "Numerical argument out of domain",           \
    [34] = "Numerical result out of range",                                    \
    [35] = "Resource deadlock avoided", [36] = "File name too long",           \
    [37] = "No locks available", [38] = "Function not implemented",            \
    [39] = "Directory not empty", [40] = "Too many levels of symbolic links",  \
    [41] = "No message of desired type", [42] = "Identifier removed",          \
    [43] = "Channel number out of range", [44] = "Level 2 not synchronized",   \
    [45] = "Level 3 halted", [46] = "Level 3 reset",                           \
    [47] = "Link number out of range", [48] = "Protocol driver not attached",  \
    [49] = "No CSI structure available", [50] = "Level 2 halted",              \
    [51] = "Invalid exchange", [52] = "Invalid request descriptor",            \
    [53] = "Exchange full", [54] = "No anode", [55] = "Invalid request code",  \
    [56] = "Invalid slot", [57] = "Bad font file format",                      \
    [58] = "Device not a stream", [59] = "No data available",                  \
    [60] = "Timer expired", [61] = "Out of streams resources",                 \
    [62] = "Machine is not on the network", [63] = "Package not installed",    \
    [64] = "Object is remote", [65] = "Link has been severed",                 \
    [66] = "Advertise error", [67] = "Srmount error",                          \
    [68] = "Communication error on send", [69] = "Protocol error",             \
    [70] = "Multihop attempted", [71] = "RFS specific error",                  \
    [72] = "Bad message", [73] = "Value too large for defined data type",      \
    [74] = "Name not unique on network",                                       \
    [75] = "File descriptor in bad state", [76] = "Remote address changed",    \
    [77] = "Can not access a needed shared library",                           \
    [78] = "Accessing a corrupted shared library",                             \
    [79] = ".lib section in a.out corrupted",                                  \
    [80] = "Attempting to link in too many shared libraries",                  \
    [81] = "Cannot exec a shared library directly",                            \
    [82] = "Invalid or incomplete multibyte or wide character",                \
    [83] = "Interrupted system call should be restarted",                      \
    [84] = "Streams pipe error", [85] = "Too many users",                      \
    [86] = "Socket operation on non-socket",                                   \
    [87] = "Destination address required", [88] = "Message too long",          \
    [89] = "Protocol wrong type for socket", [90] = "Protocol not available",  \
    [91] = "Protocol not supported", [92] = "Socket type not supported",       \
    [93] = "Operation not supported", [94] = "Protocol family not supported",  \
    [95] = "Address family not supported by protocol",                         \
    [96] = "Address already in use", [97] = "Cannot assign requested address", \
    [98] = "Network is down", [99] = "Network is unreachable",                 \
    [100] = "Network dropped connection on reset",                             \
    [101] = "Software caused connection abort",                                \
    [102] = "Connection reset by peer", [103] = "No buffer space available",   \
    [104] = "Transport endpoint is already connected",                         \
    [105] = "Transport endpoint is not connected",                             \
    [106] = "Cannot send after transport endpoint shutdown",                   \
    [107] = "Too many references: cannot splice",                              \
    [108] = "Connection timed out", [109] = "Connection refused",              \
    [110] = "Host is down", [111] = "No route to host",                        \
    [112] = "Operation already in progress",                                   \
    [113] = "Operation now in progress", [114] = "Stale file handle",          \
    [115] = "Structure needs cleaning", [116] = "Not a XENIX named type file", \
    [117] = "No XENIX semaphores available", [118] = "Is a named type file",   \
    [119] = "Remote I/O error", [120] = "Disk quota exceeded",                 \
    [121] = "No medium found", [122] = "Wrong medium type",                    \
    [123] = "Operation canceled", [124] = "Required key not available",        \
    [125] = "Key has expired", [126] = "Key has been revoked",                 \
    [127] = "Key was rejected by service", [128] = "Owner died",               \
    [129] = "State not recoverable",                                           \
    [130] = "Operation not possible due to RF-kill",                           \
    [131] = "Memory page has hardware error"                                   \
  }
#else
#error "Unsupported operating system"
#endif

#endif