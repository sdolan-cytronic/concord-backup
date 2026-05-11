# Picker state. Latched on /picker/state (transient_local QoS).
# Subscribers (e.g. api_node) use this as the single source of truth for
# picker lifecycle + operator-intervention prompts.

# State machine values:
#   IDLE                    — no order in flight
#   PICKING                 — order in flight, no error
#   ERROR_BIN_EMPTY         — detection returned no pickable items
#   ERROR_DROP              — item slipped during pickup or in transit (lost grip)
#   ERROR_NO_DROP_DETECTED  — vacuum released at chute, no beam-break observed
#   ERROR_AUTOBAGGER        — autobagger reported a fault
#   ABORTING                — abort cleanup running (bagger cycle + home move)
#   INDICATING_DROP_LOCATION — driving arm back to where mid-transit suction was lost (visual cue)
#   ABORTED                 — operator aborted the order
string state

# Set when state is one of the ERROR_* values.
# Empty string for non-error states. Used by /picker/resolve_error to
# guard against stale resolves.
string event_id

# Current pick number within the order (1-indexed). 0 when no order in flight.
int32 pick_number

# Hostname of the picker machine.
string machine_id

# Time the state was entered (publisher's clock).
builtin_interfaces/Time timestamp

# Free-form JSON for error context (grip_quality, last detection xyz, etc.).
# Empty "{}" for non-error states.
string context_json
