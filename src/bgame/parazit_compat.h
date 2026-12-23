#ifndef BGAME_PARAZIT_COMPAT_H
#define BGAME_PARAZIT_COMPAT_H

// Established wire tokens and identity inputs are part of the compatibility protocol.
#define PARAZIT_WIRE_PRZAC_CVAR_REQ "jxac_cvar_req"
#define PARAZIT_WIRE_PRZAC_CVAR_RESP "jxac_cvar_resp"
#define PARAZIT_WIRE_PRZAC_HEARTBEAT "jxac_heartbeat"
#define PARAZIT_WIRE_PRZAC_MEMORY_HIT "jxac_memory_hit"
#define PARAZIT_WIRE_PRZAC_MEMORY_STATUS "jxac_memory_status"
#define PARAZIT_WIRE_PRZAC_MODULE_COMPLETE "jxac_module_complete"
#define PARAZIT_WIRE_PRZAC_MODULE_DIGEST "jxac_module_digest"
#define PARAZIT_WIRE_PRZAC_MODULE_MD5 "jxac_module_md5"
#define PARAZIT_WIRE_PRZAC_MODULE "jxac_module"
#define PARAZIT_WIRE_PRZAC_SS_COMPLETE "jxac_ss_complete"
#define PARAZIT_WIRE_PRZAC_SS_DATA "jxac_ss_data"
#define PARAZIT_WIRE_PRZAC_SS_FAILED "jxac_ss_failed"
#define PARAZIT_WIRE_PRZAC_SS_REQ "jxac_ss_req"
#define PARAZIT_WIRE_PRZAC_VIOLATION "jxac_violation"
#define PARAZIT_WIRE_STATE_REQUEST "xmod_request"
#define PARAZIT_WIRE_CLIENT_TITLE "cg_xmod_title"
#define PARAZIT_LEGACY_CLIENT_HASH_SALT "xmod-unix-client"
#define PARAZIT_LEGACY_SERVER_HASH_SALT "xmod-server"
#define PARAZIT_LEGACY_BOT_HASH_PREFIX "XMOD_BOT_"
#define PARAZIT_LEGACY_GUID_FILENAME "xmodguid.dat"
#define PARAZIT_LEGACY_INFO_COMMAND "xmodinfo"
#define PARAZIT_LEGACY_WATERMARK "xmod"
#define PARAZIT_LEGACY_SYNC_COMMAND "xm_sync_847"

#endif
