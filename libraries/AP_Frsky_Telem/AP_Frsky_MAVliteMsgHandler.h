#pragma once

#include "AP_Frsky_MAVlite.h"
#include "AP_Frsky_Telem.h"
#include "AP_Frsky_MAVlite_Message.h"
#include <AP_Mission/AP_Mission_config.h>

#if HAL_WITH_FRSKY_TELEM_BIDIRECTIONAL

class AP_Frsky_MAVliteMsgHandler {
public:

    FUNCTOR_TYPEDEF(send_mavlite_fn_t, bool, const AP_Frsky_MAVlite_Message &);
    AP_Frsky_MAVliteMsgHandler(send_mavlite_fn_t send_fn) :
        _send_fn(send_fn) {}

    void process_message(const AP_Frsky_MAVlite_Message &rxmsg);

    // fork (OmniDeck TOOLS page): gyro / level / simple accel / fixed-yaw compass calibrations asked
    // over MAVlite are queued by the IO thread and run on the main thread, as a GCS's are
    static void run_pending();        // main thread (AP_Vehicle scheduler)
    void send_pending_ack();          // IO thread, the one that owns this handler's tx queue

private:
    struct PendingCmd {
        mavlink_command_long_t cmd;
        AP_Frsky_MAVliteMsgHandler *owner;
        MAV_RESULT result;
        bool queued;
        bool done;
    };
    static PendingCmd _pending;
    static HAL_Semaphore _pending_sem;
    static bool runs_on_main_thread(const mavlink_command_long_t &cmd);
    static MAV_RESULT run_on_main_thread(const mavlink_command_long_t &cmd);

    // mavlite messages tx/rx methods
    bool send_message(AP_Frsky_MAVlite_Message &txmsg);

    // gcs mavlite methods
    void handle_param_request_read(const AP_Frsky_MAVlite_Message &rxmsg);
    void handle_param_set(const AP_Frsky_MAVlite_Message &rxmsg);

    void handle_command_long(const AP_Frsky_MAVlite_Message &rxmsg);
#if AP_MISSION_ENABLED
    // fork: mission download for radio scripts (OmniDeck), compact replies
    void handle_mission_request_list(const AP_Frsky_MAVlite_Message &rxmsg);
    void handle_mission_request_int(const AP_Frsky_MAVlite_Message &rxmsg);
    // fork: mission write from a radio (OmniDeck's mission editor), disarmed only
    void handle_mission_clear_all(const AP_Frsky_MAVlite_Message &rxmsg);
    void handle_mission_item_int(const AP_Frsky_MAVlite_Message &rxmsg);
    void send_mission_ack(uint16_t seq, MAV_MISSION_RESULT result);
#endif

    MAV_RESULT handle_command(const mavlink_command_long_t &mav_command_long);
    MAV_RESULT handle_command_preflight_calibration_baro(const mavlink_command_long_t &mav_command_long);
    MAV_RESULT handle_command_do_set_mode(const mavlink_command_long_t &mav_command_long);
    MAV_RESULT handle_command_do_fence_enable(const mavlink_command_long_t &mav_command_long);
    MAV_RESULT handle_command_preflight_reboot(const mavlink_command_long_t &mav_command_long);

    void send_command_ack(const MAV_RESULT mav_result, const uint16_t cmdid);

    send_mavlite_fn_t _send_fn;
};

#endif
