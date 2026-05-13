uint64 timestamp

uint8 HEIGHT_REF_UNKNOWN = 0
uint8 HEIGHT_REF_BARO = 1
uint8 HEIGHT_REF_GNSS = 2
uint8 HEIGHT_REF_RANGE = 3
uint8 HEIGHT_REF_EV = 4

uint8 RANGE_ROLE_OFF = 0
uint8 RANGE_ROLE_TERRAIN_ONLY = 1
uint8 RANGE_ROLE_AIDING_ONLY = 2
uint8 RANGE_ROLE_HEIGHT_REFERENCE = 3

uint8 configured_ref
uint8 active_ref
uint8 fuse_mask
uint8 semantics
uint8 range_role

bool ref_fallback
bool range_aid_only
