#pragma once
#include <cstdint>

const int SUCCESS = 0;
const int FAILURE = 1;

const unsigned int INITIAL_PLAYERS = 1;
const char SERVER_QUIT_CHAR = 'q';

const char* const CMD_LIST = "list";
const char* const CMD_CREATE = "create";
const char* const CMD_JOIN = "join";
const char* const CMD_END = "end";

const char* const CREATE_SUCCESS_MSG = "Game created successfully";
const char* const CREATE_FAILURE_MSG = "Game creation failed";
const char* const JOIN_SUCCESS_MSG = "Joined successfully";
const char* const JOIN_FAILURE_MSG = "Failed to join";

const char* const GAME_FULL_PREFIX = "Game full ";
const char* const GAME_FULL_SUFFIX = "...";

const char* const LIST_SEPARATOR = "/";
const char* const SPACE_SEPARATOR = " ";
const char* const NEXT_LINE = "\n";

const char* const UNEXPECTED_ERROR_MSG = "Unexpected error: ";
const char* const UNKNOWN_ERROR_MSG = "Unknown error";
const char* const SERVER_ERROR_MSG = "Server connection error: ";
const char* const SOCKET_ERROR_MSG = "Socket error: ";
const char* const UNKNOWN_OPERATOR_MSG = "Unknown operation";

const uint8_t PLAYER_INVENTORY_CAPACITY = 9;
inline constexpr uint8_t CHEST_INVENTORY_CAPACITY = 30;
inline constexpr uint16_t INVENTORY_STACK_LIMIT = 50;
const uint16_t PLAYER_INITIAL_HEALTH = 100;
const uint16_t PLAYER_INITIAL_ENERGY = 100;

const float TICK_MS = 1000.0f / 30.0f;
const int SPAWN_X = 1000;
const int SPAWN_Y = 1000;
const int PLAYER_STEP = 4;

const char* const EMPTY_USERNAME_MSG = "userName cannot be empty";
const char* const MESSAGE_TOO_LONG_MSG = "message too long";
const char* const STRING_TOO_LONG_MSG = "string too long";
const char* const CONNECTION_CLOSED_MSG = "connection closed";
const unsigned int PROTOCOL_BITS_PER_BYTE = 8;
const unsigned int PROTOCOL_BYTE_MASK = 0xFF;
const unsigned int PROTOCOL_BUFFER_RESERVE = 64;
const char PROTOCOL_STRING_FILL = '\0';
const char* const QUEUE_CLOSED_MSG = "The queue is closed";
const char* const QUEUE_ALREADY_CLOSED_MSG = "The queue is already closed.";
const char* const SOCKET_RECV_FAILED_MSG = "socket recv failed";
const char* const SOCKET_SEND_FAILED_MSG = "socket send failed";
const char* const SOCKET_ACCEPT_FAILED_MSG = "socket accept failed";
const char* const SOCKET_SHUTDOWN_FAILED_MSG = "socket shutdown failed";
const char* const UNKNOWN_SHUTDOWN_MSG = "Unknow shutdown value";
const char* const SOCKET_CONNECT_FAILED_MSG = "socket construction failed (connect to %s:%s)";
const char* const SOCKET_LISTEN_FAILED_MSG = "socket construction failed (listen on %s)";
const char* const SOCKET_PARTIAL_RECV_MSG = "socket received only %d of %d bytes";
const char* const SOCKET_PARTIAL_SEND_MSG = "socket sent only %d of %d bytes";
const char* const RESOLUTION_FAILED_MSG = "Name resolution failed for hostname '%s' y servname '%s'";
const char* const MAP_INVALID_FIELD_MSG = "Invalid map field: ";
const char* const MAP_SHAPE_EMPTY_MSG = "Shape: empty";
const char* const MAP_SHAPE_ROWS_MUST_ALL_HAVE_THE_SAME_LENGTH_MSG = "Shape: rows must all have the same length";
const char* const MAP_SHAPE_NEEDS_AT_LEAST_ONE_DOOR_D_MSG = "Shape: needs at least one door 'D'";
const char* const MAP_SHAPE_DOOR_OUTSIDE_THE_SHAPE_MSG = "Shape: door outside the shape";
const char* const MAP_BUILDING_WITHOUT_A_SHAPE_MSG = "building without a shape";
const char* const MAP_PORTAL_WITHOUT_A_SPRITE_MSG = "portal without a sprite";
const char* const MAP_PORTAL_WITHOUT_A_SHAPE_MSG = "portal without a shape";
const char* const PROTOCOL_INVALID_GROUND_ITEM_MSG = "Invalid ground item";
const char* const PROTOCOL_UNKNOWN_ZONE_MSG = "Unknown zone";
const char* const PROTOCOL_UNKNOWN_INTERIOR_MSG = "Unknown interior";
const char* const PROTOCOL_OPEN_CHEST_DOES_NOT_BELONG_TO_THE_PLAYER_ZONE_MSG = "Open chest does not belong to the player zone";
const char* const PROTOCOL_INVALID_FURNITURE_MSG = "Invalid furniture";
const char* const PROTOCOL_DUPLICATE_FURNITURE_IDENTIFIER_MSG = "Duplicate furniture identifier";
const char* const PROTOCOL_UNKNOWN_ZONEDATA_MSG = "Unknown ZoneData";
const char* const PROTOCOL_INVALID_OPEN_CHEST_FLAG_MSG = "Invalid open chest flag";
const char* const PROTOCOL_INVALID_OPEN_CHEST_MSG = "Invalid open chest";
const char* const PROTOCOL_INVALID_CHEST_SLOT_MSG = "Invalid chest slot";
const char* const PROTOCOL_UNKNOWN_NPC_MSG = "Unknown NPC";
const char* const PROTOCOL_FLOOR_TOO_LARGE_MSG = "floor too large";
const char* const PROTOCOL_UNKNOWN_FRAME_PIECE_MSG = "Unknown frame piece";
const char* const PROTOCOL_UNKNOWN_PORTAL_TYPE_MSG = "Unknown portal type";
const uint32_t PROTOCOL_MAX_FLOOR = 1024 * 1024;
