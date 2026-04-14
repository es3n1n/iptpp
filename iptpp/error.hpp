#pragma once
#include <intel-pt.h>

namespace iptpp {
    enum struct ErrorCode : int {
        OK = pte_ok,
        INTERNAL = pte_internal,
        INVALID = pte_invalid,
        NO_SYNC = pte_nosync,
        BAD_OPC = pte_bad_opc,
        BAD_PACKET = pte_bad_packet,
        BAD_CONTEXT = pte_bad_context,
        EOS = pte_eos,
        BAD_QUERY = pte_bad_query,
        NO_MEM = pte_nomem,
        BAD_CONFIG = pte_bad_config,
        NO_IP = pte_noip,
        IP_SUPPRESSED = pte_ip_suppressed,
        NO_MAP = pte_nomap,
        BAD_INSN = pte_bad_insn,
        NO_TIME = pte_no_time,
        NO_CBR = pte_no_cbr,
        BAD_IMAGE = pte_bad_image,
        BAD_LOCK = pte_bad_lock,
        NOT_SUPPORTED = pte_not_supported,
        RETSTACK_EMPTY = pte_retstack_empty,
        BAD_RETCOMP = pte_bad_retcomp,
        BAD_STATUS_UPDATE = pte_bad_status_update,
        NO_ENABLE = pte_no_enable,
        EVENT_IGNORED = pte_event_ignored,
        OVERFLOW_ = pte_overflow,
        BAD_FILE = pte_bad_file,
        BAD_CPU = pte_bad_cpu,
    };

    [[nodiscard]] inline ErrorCode to_error(const int status) {
        return static_cast<ErrorCode>(-status);
    }

    [[nodiscard]] inline const char* error_str(const ErrorCode ec) {
        return pt_errstr(static_cast<pt_error_code>(ec));
    }

    namespace status {
        inline constexpr int EVENT_PENDING = pts_event_pending;
        inline constexpr int IP_SUPPRESSED = pts_ip_suppressed;
        inline constexpr int EOS = pts_eos;
    } // namespace status
} // namespace iptpp
