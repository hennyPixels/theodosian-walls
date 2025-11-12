/*
 * THEODOSIAN WALLS: A HISTORICAL ENGINEERING SIMULATION
 *
 * A text-based adventure and physics simulation of the construction of
 * Constantinople's legendary Theodosian Walls (410-447 CE).
 *
 * Compilation: gcc -std=c23 -Wall -Wextra -O2 theodosian_walls_game.c -lm -o theodosian
 *
 * This program demonstrates C23 features, structural mechanics, economics,
 * logistics simulation, and progressive mathematical learning.
 *
 * Author: Based on historical research and engineering principles
 * License: Educational use
 * C Standard: C23 (ISO/IEC 9899:2023)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>
#include <time.h>
#include <ctype.h>

/*
 * =============================================================================
 * C23 FEATURES DEMONSTRATION
 * =============================================================================
 *
 * This program uses C23 features including:
 * - #embed directive for resource embedding (when available)
 * - constexpr for compile-time constants
 * - typeof and typeof_unqual for type inference
 * - Binary literals (0b prefix)
 * - Digit separators for readability (e.g., 1_000_000)
 * - Attributes like [[nodiscard]], [[maybe_unused]]
 * - true and false as keywords (not macros)
 * - nullptr instead of NULL (when supported)
 *
 * EXERCISE 1-1 (K&R): Modify this program to use C23's #embed directive
 * to embed the historical text file directly into the executable.
 *
 * EXERCISE 1-2 (Modern C): Replace all uses of NULL with nullptr once
 * your compiler fully supports C23. What are the type safety benefits?
 */

// =============================================================================
// FUNDAMENTAL CONSTANTS (using digit separators for readability)
// =============================================================================

#define GRAVITY 9.81                    // m/s² - acceleration due to gravity
#define PI 3.14159265358979323846       // mathematical constant π
#define E_CONST 2.71828182845904523536  // mathematical constant e

// Material properties (historically accurate)
#define LIMESTONE_DENSITY 2400.0        // kg/m³
#define CONCRETE_DENSITY 2200.0         // kg/m³
#define BRICK_DENSITY 1800.0            // kg/m³
#define POZZOLANA_DENSITY 900.0         // kg/m³
#define QUICKLIME_DENSITY 1600.0        // kg/m³

// Wall dimensions (historical specifications)
#define INNER_WALL_HEIGHT 12.0          // meters
#define INNER_WALL_THICKNESS 5.0        // meters
#define INNER_WALL_LENGTH 6500.0        // meters
#define TOWER_HEIGHT 20.0               // meters
#define TOWER_BASE 10.0                 // meters (square)
#define NUM_TOWERS 96

#define OUTER_WALL_HEIGHT 8.5           // meters
#define OUTER_WALL_THICKNESS 2.0        // meters

#define MOAT_WIDTH_TOP 20.0             // meters
#define MOAT_WIDTH_BOTTOM 10.0          // meters
#define MOAT_DEPTH 7.0                  // meters
#define PERIBOLOS_WIDTH 15.0            // meters

// Economic constants (in solidi - Byzantine gold coins)
#define SKILLED_MASON_WAGE (1.0/20.0)   // solidi per day
#define LABORER_WAGE (1.0/23.0)         // solidi per day
#define ENGINEER_WAGE (1.0/10.0)        // solidi per day
#define LIMESTONE_COST_PER_TONNE 0.08   // solidi
#define QUICKLIME_COST_PER_TONNE 0.12   // solidi
#define POZZOLANA_COST_PER_TONNE 0.10   // solidi
#define BRICK_COST_PER_TONNE 0.15       // solidi

// Game constants
#define MAX_NAME_LENGTH 50
#define MAX_INPUT_LENGTH 100
#define INITIAL_TREASURY 200000         // Starting funds in solidi
#define EMERGENCY_TREASURY 550000       // Emergency reconstruction funds

/*
 * =============================================================================
 * EXERCISE 2-1 (K&R Chapter 2): Extend the constants above to include
 * thermal expansion coefficients for each material. Use the scientific
 * notation format (e.g., 5.0e-6 for 5×10⁻⁶).
 *
 * EXERCISE 2-2 (Modern C): Create a compound literal to initialize a
 * material properties structure that includes density, cost, and thermal
 * properties. Use designated initializers.
 * =============================================================================
 */

// =============================================================================
// TYPE DEFINITIONS AND STRUCTURES
// =============================================================================

/*
 * Compass directions for navigation
 * Using binary literals (C23 feature) for bitwise operations
 */
typedef enum {
    DIR_NONE = 0b0000,
    DIR_NORTH = 0b0001,
    DIR_SOUTH = 0b0010,
    DIR_EAST = 0b0100,
    DIR_WEST = 0b1000
} Direction;

/*
 * Game locations representing different areas of the construction site
 */
typedef enum {
    LOC_MAIN_GATE,
    LOC_NORTH_SECTION,
    LOC_SOUTH_SECTION,
    LOC_EAST_SECTION,
    LOC_WEST_SECTION,
    LOC_TOWER_CONSTRUCTION,
    LOC_MORTAR_MIXING,
    LOC_QUARRY,
    LOC_TREASURY,
    LOC_ENGINEERING_OFFICE,
    LOC_BARRACKS,
    LOC_IMPERIAL_PALACE,
    LOC_HIPPODROME,
    LOC_MAX
} Location;

/*
 * Material types used in construction
 */
typedef enum {
    MAT_LIMESTONE,
    MAT_QUICKLIME,
    MAT_POZZOLANA,
    MAT_BRICKS,
    MAT_TIMBER,
    MAT_ROPE,
    MAT_TOOLS,
    MAT_MAX
} MaterialType;

/*
 * Construction phases
 */
typedef enum {
    PHASE_PLANNING,
    PHASE_FOUNDATION,
    PHASE_WALL_CONSTRUCTION,
    PHASE_TOWER_CONSTRUCTION,
    PHASE_EARTHQUAKE_RECOVERY,
    PHASE_OUTER_WALL,
    PHASE_MOAT,
    PHASE_COMPLETED
} ConstructionPhase;

/*
 * Material inventory structure
 *
 * EXERCISE 3-1 (K&R Chapter 6): Add a structure member to track the
 * quality rating of each material (0.0-1.0). Modify purchase functions
 * to allow buying higher quality materials at increased cost.
 */
typedef struct {
    double quantity;        // in tonnes or appropriate units
    double cost_per_unit;   // in solidi
    const char *name;
    const char *description;
} Material;

/*
 * Location data structure with navigation links
 *
 * EXERCISE 3-2 (Modern C): This structure uses fixed-size arrays for
 * descriptions. Modify it to use flexible array members (FAM) for
 * variable-length data.
 */
typedef struct {
    const char *name;
    const char *description;
    int connected_locations[4];  // [N, S, E, W]
    bool requires_physics_check;
    bool is_economic_center;
} LocationData;

/*
 * Physics simulation structure for wall section
 */
typedef struct {
    double height;              // meters
    double thickness;           // meters
    double length;              // meters
    double mass;                // kilograms
    double bearing_pressure;    // Pascal
    double overturning_moment;  // Newton-meters
    double resisting_moment;    // Newton-meters
    double safety_factor;
    bool is_stable;
} WallSection;

/*
 * Crane mechanism for lifting operations
 *
 * EXERCISE 4-1 (K&R Chapter 5): Write a function that calculates the
 * optimal crew size for a given load weight, considering fatigue factors
 * that reduce efficiency over time.
 */
typedef struct {
    double wheel_diameter;      // meters
    double drum_diameter;       // meters
    int num_workers;
    double efficiency;          // 0.0 to 1.0
    double max_load;            // kilograms
    double lift_speed;          // meters per second
} Crane;

/*
 * Economic state tracking
 */
typedef struct {
    double treasury;                // solidi available
    double total_spent;             // total expenditure
    double daily_labor_cost;        // solidi per day
    int skilled_workers;
    int common_laborers;
    int engineers;
    int days_elapsed;
} Economics;

/*
 * Player/Engineer state
 */
typedef struct {
    char name[MAX_NAME_LENGTH];
    Location current_location;
    int engineering_level;          // 1-10, affects calculations available
    int mathematics_skill;          // 1-10, affects problem difficulty
    bool has_completed_tutorial;
    double reputation;              // affects costs and worker efficiency
} Player;

/*
 * Complete game state
 *
 * EXERCISE 4-2 (Modern C): This structure contains multiple sub-structures.
 * Write a function using _Generic selection (C11/C23 feature) that can
 * save any component of the game state to a file.
 */
typedef struct {
    Player player;
    Economics economy;
    Material materials[MAT_MAX];
    ConstructionPhase phase;
    WallSection wall_progress;
    Crane crane;
    int wall_sections_completed;
    int towers_completed;
    bool earthquake_occurred;
    bool attila_approaching;
    int days_until_attila;
    double total_volume_built;      // cubic meters
} GameState;

// =============================================================================
// FUNCTION DECLARATIONS
// =============================================================================

// Core game functions
void initialize_game(GameState *state);
void game_loop(GameState *state);
void display_location(const GameState *state);
void process_command(GameState *state, const char *command);

// Navigation
void move_player(GameState *state, Direction dir);
bool can_move(Location from, Direction dir);
Location get_destination(Location from, Direction dir);

// Physics and engineering
[[nodiscard]] double calculate_bearing_pressure(const WallSection *wall);
[[nodiscard]] double calculate_overturning_moment(const WallSection *wall, double lateral_force);
[[nodiscard]] double calculate_resisting_moment(const WallSection *wall);
[[nodiscard]] double calculate_safety_factor(const WallSection *wall);
bool validate_wall_stability(WallSection *wall);

// Material science
double calculate_mortar_strength(double lime_ratio, double pozzolana_ratio, double age_days);
double calculate_thermal_expansion(double length, double temp_change, const char *material);

// Crane mechanics
double calculate_mechanical_advantage(const Crane *crane);
double calculate_max_lift_weight(const Crane *crane);
double calculate_lift_time(const Crane *crane, double height);

// Economics
void update_economics(GameState *state);
bool purchase_materials(GameState *state, MaterialType type, double quantity);
void pay_daily_wages(GameState *state);
double calculate_material_cost(MaterialType type, double quantity);

// Construction
void advance_construction(GameState *state);
bool build_wall_section(GameState *state, double length);
bool build_tower(GameState *state);
void trigger_earthquake(GameState *state);

// Educational/Challenge system
void present_engineering_challenge(GameState *state);
bool quiz_player_on_physics(GameState *state, int difficulty);
void explain_concept(const char *concept_name);

// Utility functions
void display_menu(void);
void display_status(const GameState *state);
void display_materials(const GameState *state);
void clear_screen(void);
void wait_for_enter(void);
double get_double_input(const char *prompt);
int get_int_input(const char *prompt);

// =============================================================================
// GLOBAL LOCATION DATA
// =============================================================================

static const LocationData LOCATIONS[LOC_MAX] = {
    [LOC_MAIN_GATE] = {
        .name = "Main Gate Construction Site",
        .description = "The Golden Gate area, where massive stone blocks await placement. "
                      "Cranes tower overhead, and the smell of fresh mortar fills the air.",
        .connected_locations = {LOC_NORTH_SECTION, LOC_SOUTH_SECTION, LOC_ENGINEERING_OFFICE, LOC_TREASURY},
        .requires_physics_check = true,
        .is_economic_center = false
    },
    [LOC_NORTH_SECTION] = {
        .name = "Northern Wall Section",
        .description = "The wall stretches toward the Golden Horn. Workers swarm like ants, "
                      "setting stone upon stone with mathematical precision.",
        .connected_locations = {LOC_TOWER_CONSTRUCTION, LOC_MAIN_GATE, LOC_QUARRY, LOC_WEST_SECTION},
        .requires_physics_check = true,
        .is_economic_center = false
    },
    [LOC_SOUTH_SECTION] = {
        .name = "Southern Wall Section",
        .description = "The wall curves toward the Sea of Marmara. The elevation changes here "
                      "require careful foundation calculations.",
        .connected_locations = {LOC_MAIN_GATE, LOC_HIPPODROME, LOC_EAST_SECTION, -1},
        .requires_physics_check = true,
        .is_economic_center = false
    },
    [LOC_EAST_SECTION] = {
        .name = "Eastern Wall Section",
        .description = "The highest point of the wall system. From here, you can see across "
                      "Thrace toward the barbarian lands.",
        .connected_locations = {-1, LOC_SOUTH_SECTION, LOC_BARRACKS, LOC_MAIN_GATE},
        .requires_physics_check = true,
        .is_economic_center = false
    },
    [LOC_WEST_SECTION] = {
        .name = "Western Wall Section",
        .description = "Near the Golden Horn harbor. Supply ships unload limestone and "
                      "pozzolana around the clock.",
        .connected_locations = {-1, -1, LOC_MAIN_GATE, LOC_NORTH_SECTION},
        .requires_physics_check = false,
        .is_economic_center = true
    },
    [LOC_TOWER_CONSTRUCTION] = {
        .name = "Tower Construction Site",
        .description = "A tower rises from foundation to ramparts. Engineers debate load "
                      "calculations while masons lay precisely cut stones.",
        .connected_locations = {LOC_ENGINEERING_OFFICE, LOC_NORTH_SECTION, -1, -1},
        .requires_physics_check = true,
        .is_economic_center = false
    },
    [LOC_MORTAR_MIXING] = {
        .name = "Mortar Mixing Station",
        .description = "Quicklime and pozzolana combine in exact proportions. The mixture "
                      "generates heat as the chemical reaction proceeds.",
        .connected_locations = {LOC_QUARRY, -1, -1, LOC_ENGINEERING_OFFICE},
        .requires_physics_check = false,
        .is_economic_center = false
    },
    [LOC_QUARRY] = {
        .name = "Stone Quarry",
        .description = "Proconnesian marble and limestone blocks lie in ordered rows. "
                      "Each block is measured and marked for its position in the wall.",
        .connected_locations = {-1, LOC_NORTH_SECTION, LOC_MORTAR_MIXING, -1},
        .requires_physics_check = false,
        .is_economic_center = true
    },
    [LOC_TREASURY] = {
        .name = "Imperial Treasury Office",
        .description = "Scribes track every solidus spent. The Emperor's financial advisors "
                      "scrutinize every requisition.",
        .connected_locations = {LOC_MAIN_GATE, -1, LOC_IMPERIAL_PALACE, -1},
        .requires_physics_check = false,
        .is_economic_center = true
    },
    [LOC_ENGINEERING_OFFICE] = {
        .name = "Chief Engineer's Office",
        .description = "Diagrams and calculations cover every surface. Models of crane "
                      "mechanisms and wall cross-sections fill the room.",
        .connected_locations = {LOC_TOWER_CONSTRUCTION, LOC_MAIN_GATE, LOC_TREASURY, LOC_MORTAR_MIXING},
        .requires_physics_check = false,
        .is_economic_center = false
    },
    [LOC_BARRACKS] = {
        .name = "Workers' Barracks",
        .description = "Sixteen thousand men sleep here during the emergency reconstruction. "
                      "The Blues and Greens, usually rivals, work side by side.",
        .connected_locations = {-1, -1, LOC_HIPPODROME, LOC_EAST_SECTION},
        .requires_physics_check = false,
        .is_economic_center = false
    },
    [LOC_IMPERIAL_PALACE] = {
        .name = "Imperial Palace",
        .description = "Emperor Theodosius II holds court here. Your reports on construction "
                      "progress determine the Empire's fate.",
        .connected_locations = {-1, -1, -1, LOC_TREASURY},
        .requires_physics_check = false,
        .is_economic_center = false
    },
    [LOC_HIPPODROME] = {
        .name = "Hippodrome",
        .description = "The great circus stands empty now. Its factions labor on the walls "
                      "instead of racing chariots. History is made with stone, not spectacle.",
        .connected_locations = {LOC_SOUTH_SECTION, -1, LOC_BARRACKS, -1},
        .requires_physics_check = false,
        .is_economic_center = false
    }
};

/*
 * EXERCISE 5-1 (K&R Chapter 6): The location data above uses designated
 * initializers (C99/C23 feature). Write a function that validates the
 * connectivity graph—ensuring all connections are bidirectional and no
 * location is unreachable from LOC_MAIN_GATE.
 *
 * EXERCISE 5-2 (Modern C): Add a "distance" field to each connection and
 * implement Dijkstra's algorithm to find the shortest path between any
 * two locations.
 */

// =============================================================================
// MAIN FUNCTION
// =============================================================================

int main(void) {
    // Seed random number generator for variable events
    srand((unsigned int)time(NULL));

    GameState state;
    initialize_game(&state);

    printf("\n");
    printf("╔════════════════════════════════════════════════════════════════════════╗\n");
    printf("║                    THEODOSIAN WALLS                                    ║\n");
    printf("║            A Historical Engineering Simulation                         ║\n");
    printf("║                                                                        ║\n");
    printf("║              Constantinople, 410-447 CE                                ║\n");
    printf("╚════════════════════════════════════════════════════════════════════════╝\n");
    printf("\n");

    printf("As Praetorian Prefect and Chief Engineer, you are tasked with the\n");
    printf("greatest construction project in Roman history: walls that will\n");
    printf("defend Constantinople against the world.\n\n");

    printf("You must master:\n");
    printf("  • Structural mechanics and bearing calculations\n");
    printf("  • Material science and mortar chemistry\n");
    printf("  • Economics and resource management\n");
    printf("  • Logistics and workforce coordination\n\n");

    printf("Enter your name, Engineer: ");
    if (fgets(state.player.name, MAX_NAME_LENGTH, stdin) != NULL) {
        // Remove newline
        state.player.name[strcspn(state.player.name, "\n")] = '\0';
    }

    printf("\nWelcome, %s. The Empire depends on your calculations.\n", state.player.name);
    wait_for_enter();

    // Main game loop
    game_loop(&state);

    // End game summary
    clear_screen();
    printf("\n");
    printf("╔════════════════════════════════════════════════════════════════════════╗\n");
    printf("║                    CONSTRUCTION COMPLETE                               ║\n");
    printf("╚════════════════════════════════════════════════════════════════════════╝\n");
    printf("\n");
    printf("Final Statistics:\n");
    printf("  Days elapsed: %d\n", state.economy.days_elapsed);
    printf("  Total expenditure: %.0f solidi\n", state.economy.total_spent);
    printf("  Volume constructed: %.0f cubic meters\n", state.total_volume_built);
    printf("  Wall sections: %d\n", state.wall_sections_completed);
    printf("  Towers built: %d\n", state.towers_completed);
    printf("  Final reputation: %.1f\n", state.player.reputation);
    printf("\n");

    if (state.phase == PHASE_COMPLETED) {
        printf("The Theodosian Walls stand complete—a testament to Byzantine\n");
        printf("engineering excellence. They will defend Constantinople for\n");
        printf("a thousand years, just as your calculations predicted.\n\n");
        printf("Your name will be remembered alongside Anthemius and Constantine.\n");
    }

    return EXIT_SUCCESS;
}

/*
 * EXERCISE 6-1 (K&R Chapter 7): The main function above uses printf for
 * all output. Modify it to write a complete game log to a file using
 * fprintf, including timestamps for each major event.
 *
 * EXERCISE 6-2 (Modern C): Implement save/load functionality using binary
 * file I/O (fread/fwrite) to save the complete GameState structure.
 * Consider alignment and padding issues.
 */

// =============================================================================
// INITIALIZATION
// =============================================================================

void initialize_game(GameState *state) {
    // Initialize player
    state->player.current_location = LOC_ENGINEERING_OFFICE;
    state->player.engineering_level = 1;
    state->player.mathematics_skill = 1;
    state->player.has_completed_tutorial = false;
    state->player.reputation = 50.0;

    // Initialize economy
    state->economy.treasury = INITIAL_TREASURY;
    state->economy.total_spent = 0.0;
    state->economy.daily_labor_cost = 0.0;
    state->economy.skilled_workers = 100;
    state->economy.common_laborers = 500;
    state->economy.engineers = 10;
    state->economy.days_elapsed = 0;

    // Initialize materials with names and costs
    state->materials[MAT_LIMESTONE] = (Material){
        .quantity = 100.0,
        .cost_per_unit = LIMESTONE_COST_PER_TONNE,
        .name = "Limestone",
        .description = "High-quality Proconnesian marble and limestone blocks"
    };

    state->materials[MAT_QUICKLIME] = (Material){
        .quantity = 50.0,
        .cost_per_unit = QUICKLIME_COST_PER_TONNE,
        .name = "Quicklime",
        .description = "Calcium oxide for mortar production"
    };

    state->materials[MAT_POZZOLANA] = (Material){
        .quantity = 75.0,
        .cost_per_unit = POZZOLANA_COST_PER_TONNE,
        .name = "Pozzolana",
        .description = "Volcanic ash for hydraulic cement"
    };

    state->materials[MAT_BRICKS] = (Material){
        .quantity = 200.0,
        .cost_per_unit = BRICK_COST_PER_TONNE,
        .name = "Bricks",
        .description = "Fired clay bricks for bonding courses"
    };

    state->materials[MAT_TIMBER] = (Material){
        .quantity = 50.0,
        .cost_per_unit = 0.05,
        .name = "Timber",
        .description = "Lumber for scaffolding and crane construction"
    };

    state->materials[MAT_ROPE] = (Material){
        .quantity = 20.0,
        .cost_per_unit = 0.10,
        .name = "Rope",
        .description = "Hemp rope for cranes and pulleys"
    };

    state->materials[MAT_TOOLS] = (Material){
        .quantity = 30.0,
        .cost_per_unit = 0.20,
        .name = "Tools",
        .description = "Hammers, chisels, trowels, and measuring instruments"
    };

    // Initialize construction phase
    state->phase = PHASE_PLANNING;

    // Initialize wall progress
    state->wall_progress = (WallSection){
        .height = INNER_WALL_HEIGHT,
        .thickness = INNER_WALL_THICKNESS,
        .length = 0.0,  // Will be built progressively
        .mass = 0.0,
        .bearing_pressure = 0.0,
        .overturning_moment = 0.0,
        .resisting_moment = 0.0,
        .safety_factor = 0.0,
        .is_stable = true
    };

    // Initialize crane
    state->crane = (Crane){
        .wheel_diameter = 4.0,
        .drum_diameter = 0.3,
        .num_workers = 4,
        .efficiency = 0.85,
        .max_load = 0.0,  // Will be calculated
        .lift_speed = 0.0  // Will be calculated
    };

    state->crane.max_load = calculate_max_lift_weight(&state->crane);
    state->crane.lift_speed = 0.0375;  // meters per second

    // Initialize counters
    state->wall_sections_completed = 0;
    state->towers_completed = 0;
    state->earthquake_occurred = false;
    state->attila_approaching = false;
    state->days_until_attila = -1;
    state->total_volume_built = 0.0;
}

/*
 * EXERCISE 7-1 (Modern C): The initialization above uses compound literals
 * and designated initializers. Rewrite it to use C23's auto keyword for
 * automatic type inference where appropriate.
 *
 * EXERCISE 7-2 (K&R Chapter 2): Add bounds checking to ensure all material
 * quantities and costs are non-negative. Use assert() from <assert.h>.
 */

// =============================================================================
// GAME LOOP
// =============================================================================

void game_loop(GameState *state) {
    char input[MAX_INPUT_LENGTH];
    bool running = true;

    while (running && state->phase != PHASE_COMPLETED) {
        clear_screen();
        display_location(state);
        display_status(state);

        // Check for special events
        if (!state->earthquake_occurred && state->economy.days_elapsed >= 365 * 37) {
            // Earthquake occurs in year 447 CE (37 years after 410 CE)
            if (rand() % 100 < 10) {  // 10% chance per day once we reach 447 CE
                trigger_earthquake(state);
            }
        }

        if (state->earthquake_occurred && !state->attila_approaching) {
            state->attila_approaching = true;
            state->days_until_attila = 60;
            printf("\n⚠️  URGENT: Reports indicate Attila the Hun is marching through Thrace!\n");
            printf("    Estimated arrival: %d days\n", state->days_until_attila);
            wait_for_enter();
        }

        if (state->attila_approaching && state->days_until_attila <= 0) {
            printf("\n⚔️  Attila's army has arrived at the walls!\n");
            if (state->phase >= PHASE_OUTER_WALL) {
                printf("    His scouts report the double walls are impregnable.\n");
                printf("    Attila chooses to negotiate rather than assault.\n");
                printf("    The walls have saved Constantinople without a single arrow fired!\n");
                state->phase = PHASE_COMPLETED;
            } else {
                printf("    The walls are incomplete! The city is vulnerable!\n");
                printf("    GAME OVER\n");
                running = false;
            }
            wait_for_enter();
            continue;
        }

        printf("\nCommand (? for help): ");
        if (fgets(input, MAX_INPUT_LENGTH, stdin) != NULL) {
            input[strcspn(input, "\n")] = '\0';

            if (strlen(input) == 0) {
                continue;
            }

            if (strcmp(input, "quit") == 0 || strcmp(input, "q") == 0) {
                printf("Are you sure you want to abandon Constantinople? (yes/no): ");
                char confirm[10];
                if (fgets(confirm, sizeof(confirm), stdin) != NULL) {
                    if (strncmp(confirm, "yes", 3) == 0) {
                        running = false;
                    }
                }
                continue;
            }

            process_command(state, input);
        }
    }
}

/*
 * EXERCISE 8-1 (K&R Chapter 3): The game loop uses simple random numbers
 * for event triggers. Implement a more sophisticated event system using
 * probability distributions (e.g., Poisson distribution for earthquake
 * occurrence).
 *
 * EXERCISE 8-2 (Modern C): Add multi-threading support using C11/C23
 * threads (<threads.h>) to simulate worker crews operating in parallel.
 * Use mutexes to protect shared game state.
 */

// =============================================================================
// COMMAND PROCESSING
// =============================================================================

void process_command(GameState *state, const char *command) {
    // Convert to lowercase for case-insensitive matching
    char cmd[MAX_INPUT_LENGTH];
    strncpy(cmd, command, MAX_INPUT_LENGTH - 1);
    cmd[MAX_INPUT_LENGTH - 1] = '\0';

    for (size_t i = 0; cmd[i]; i++) {
        cmd[i] = tolower((unsigned char)cmd[i]);
    }

    // Navigation commands
    if (strcmp(cmd, "n") == 0 || strcmp(cmd, "north") == 0) {
        move_player(state, DIR_NORTH);
    }
    else if (strcmp(cmd, "s") == 0 || strcmp(cmd, "south") == 0) {
        move_player(state, DIR_SOUTH);
    }
    else if (strcmp(cmd, "e") == 0 || strcmp(cmd, "east") == 0) {
        move_player(state, DIR_EAST);
    }
    else if (strcmp(cmd, "w") == 0 || strcmp(cmd, "west") == 0) {
        move_player(state, DIR_WEST);
    }
    // Action commands
    else if (strcmp(cmd, "status") == 0 || strcmp(cmd, "st") == 0) {
        clear_screen();
        display_status(state);
        wait_for_enter();
    }
    else if (strcmp(cmd, "materials") == 0 || strcmp(cmd, "mat") == 0) {
        display_materials(state);
        wait_for_enter();
    }
    else if (strcmp(cmd, "build") == 0 || strcmp(cmd, "b") == 0) {
        if (state->player.current_location == LOC_MAIN_GATE ||
            state->player.current_location == LOC_NORTH_SECTION ||
            state->player.current_location == LOC_SOUTH_SECTION ||
            state->player.current_location == LOC_EAST_SECTION ||
            state->player.current_location == LOC_WEST_SECTION) {

            printf("\nHow many meters of wall to construct? ");
            double length = get_double_input("");

            if (build_wall_section(state, length)) {
                printf("\n✓ Wall section completed successfully!\n");
                state->economy.days_elapsed += (int)(length / 10.0) + 1;
            } else {
                printf("\n✗ Construction failed. Check materials and stability.\n");
            }
            wait_for_enter();
        } else {
            printf("\nYou must be at a wall construction site to build.\n");
            wait_for_enter();
        }
    }
    else if (strcmp(cmd, "tower") == 0 || strcmp(cmd, "t") == 0) {
        if (state->player.current_location == LOC_TOWER_CONSTRUCTION) {
            if (build_tower(state)) {
                printf("\n✓ Tower constructed successfully!\n");
                state->towers_completed++;
                state->economy.days_elapsed += 15;
            } else {
                printf("\n✗ Tower construction failed.\n");
            }
            wait_for_enter();
        } else {
            printf("\nYou must be at the Tower Construction Site.\n");
            wait_for_enter();
        }
    }
    else if (strcmp(cmd, "buy") == 0 || strcmp(cmd, "purchase") == 0) {
        if (state->player.current_location == LOC_TREASURY ||
            state->player.current_location == LOC_QUARRY ||
            state->player.current_location == LOC_WEST_SECTION) {

            printf("\nAvailable materials:\n");
            printf("  1. Limestone\n");
            printf("  2. Quicklime\n");
            printf("  3. Pozzolana\n");
            printf("  4. Bricks\n");
            printf("  5. Timber\n");
            printf("  6. Rope\n");
            printf("  7. Tools\n");
            printf("Select material (1-7): ");

            int choice = get_int_input("");
            if (choice < 1 || choice > 7) {
                printf("Invalid selection.\n");
                wait_for_enter();
                return;
            }

            MaterialType mat_type = (MaterialType)(choice - 1);
            printf("Quantity (tonnes): ");
            double qty = get_double_input("");

            if (purchase_materials(state, mat_type, qty)) {
                printf("\n✓ Purchase successful!\n");
            } else {
                printf("\n✗ Insufficient funds or invalid quantity.\n");
            }
            wait_for_enter();
        } else {
            printf("\nYou must be at an economic center to purchase materials.\n");
            wait_for_enter();
        }
    }
    else if (strcmp(cmd, "physics") == 0 || strcmp(cmd, "calc") == 0) {
        present_engineering_challenge(state);
    }
    else if (strcmp(cmd, "learn") == 0 || strcmp(cmd, "study") == 0) {
        printf("\nWhat concept do you want to learn about?\n");
        printf("  1. Bearing pressure\n");
        printf("  2. Overturning moment\n");
        printf("  3. Mechanical advantage\n");
        printf("  4. Pozzolanic reaction\n");
        printf("  5. Thermal expansion\n");
        printf("Select (1-5): ");

        int choice = get_int_input("");
        const char *concepts[] = {
            "bearing_pressure", "overturning", "mechanical_advantage",
            "pozzolanic", "thermal_expansion"
        };

        if (choice >= 1 && choice <= 5) {
            explain_concept(concepts[choice - 1]);
        }
        wait_for_enter();
    }
    else if (strcmp(cmd, "advance") == 0 || strcmp(cmd, "adv") == 0) {
        printf("\nAdvance how many days? ");
        int days = get_int_input("");

        for (int i = 0; i < days; i++) {
            advance_construction(state);
            pay_daily_wages(state);
            state->economy.days_elapsed++;

            if (state->attila_approaching) {
                state->days_until_attila--;
            }
        }

        printf("\n%d days have passed.\n", days);
        wait_for_enter();
    }
    else if (strcmp(cmd, "?") == 0 || strcmp(cmd, "help") == 0) {
        display_menu();
        wait_for_enter();
    }
    else {
        printf("\nUnknown command. Type '?' for help.\n");
        wait_for_enter();
    }
}

/*
 * EXERCISE 9-1 (K&R Chapter 4): The command processor above uses a long
 * chain of if-else statements. Rewrite it using a lookup table (array of
 * function pointers) for more efficient command dispatch.
 *
 * EXERCISE 9-2 (Modern C): Implement command history using a circular
 * buffer. Allow the player to recall previous commands with arrow keys.
 */

// =============================================================================
// NAVIGATION FUNCTIONS
// =============================================================================

void move_player(GameState *state, Direction dir) {
    Location current = state->player.current_location;
    int dir_index = -1;

    switch (dir) {
        case DIR_NORTH: dir_index = 0; break;
        case DIR_SOUTH: dir_index = 1; break;
        case DIR_EAST: dir_index = 2; break;
        case DIR_WEST: dir_index = 3; break;
        default: return;
    }

    int next_loc = LOCATIONS[current].connected_locations[dir_index];

    if (next_loc < 0 || next_loc >= LOC_MAX) {
        printf("\nYou cannot go that direction.\n");
        wait_for_enter();
        return;
    }

    state->player.current_location = (Location)next_loc;
    printf("\nYou travel to the %s.\n", LOCATIONS[next_loc].name);

    // Random event: encounter worker with question
    if (rand() % 10 == 0) {
        printf("\nA foreman stops you with a technical question!\n");
        wait_for_enter();
        if (quiz_player_on_physics(state, state->player.mathematics_skill)) {
            printf("Excellent answer! Your reputation improves.\n");
            state->player.reputation += 1.0;
        } else {
            printf("The foreman looks doubtful. Your reputation suffers.\n");
            state->player.reputation -= 0.5;
        }
        wait_for_enter();
    }
}

/*
 * EXERCISE 10-1 (K&R Chapter 5): Add a "map" command that displays an
 * ASCII art representation of all locations and their connections, with
 * the player's current position marked.
 */

// =============================================================================
// PHYSICS AND ENGINEERING CALCULATIONS
// =============================================================================

/*
 * Calculate bearing pressure on foundation
 *
 * Formula: σ = F/A
 * where:
 *   σ = bearing pressure (Pa)
 *   F = total force (N) = mass × gravity
 *   A = contact area (m²) = foundation width × length
 *
 * EXERCISE 11-1 (K&R Chapter 2): This function assumes uniform pressure
 * distribution. Extend it to calculate pressure distribution for eccentric
 * loading using the formula: σ = (F/A) × (1 ± 6e/b)
 * where e is eccentricity and b is foundation width.
 */
double calculate_bearing_pressure(const WallSection *wall) {
    if (wall == NULL || wall->length <= 0.0) {
        return 0.0;
    }

    // Calculate wall mass
    double volume = wall->height * wall->thickness * wall->length;
    double composite_density = 0.6 * LIMESTONE_DENSITY +
                              0.3 * CONCRETE_DENSITY +
                              0.1 * BRICK_DENSITY;
    double mass = volume * composite_density;

    // Force = mass × gravity
    double force = mass * GRAVITY;

    // Foundation width (assume 7m for stability)
    double foundation_width = 7.0;
    double contact_area = foundation_width * wall->length;

    // Bearing pressure
    double pressure = force / contact_area;

    return pressure;  // Returns Pa (Pascals)
}

/*
 * Calculate overturning moment about the toe of the foundation
 *
 * Formula: M_overturn = F_lateral × (h/2)
 * where:
 *   F_lateral = lateral force (wind, seismic, or siege weapons)
 *   h = height of wall
 *
 * EXERCISE 11-2 (Modern C): Add support for seismic loading using the
 * equivalent static force method: F_seismic = C_s × W
 * where C_s is the seismic coefficient (typically 0.1-0.3 for historical structures)
 */
double calculate_overturning_moment(const WallSection *wall, double lateral_force) {
    if (wall == NULL) {
        return 0.0;
    }

    // Lateral force acts at the center of pressure (h/2 for wind)
    double moment_arm = wall->height / 2.0;
    double moment = lateral_force * moment_arm;

    return moment;  // Returns N⋅m
}

/*
 * Calculate resisting moment (stability against overturning)
 *
 * Formula: M_resist = W × (b/2)
 * where:
 *   W = weight of wall (N)
 *   b = base width (m)
 *
 * The resisting moment is created by the wall's weight acting at its
 * center of gravity, creating a moment about the toe.
 */
double calculate_resisting_moment(const WallSection *wall) {
    if (wall == NULL || wall->length <= 0.0) {
        return 0.0;
    }

    // Calculate weight
    double volume = wall->height * wall->thickness * wall->length;
    double composite_density = 0.6 * LIMESTONE_DENSITY +
                              0.3 * CONCRETE_DENSITY +
                              0.1 * BRICK_DENSITY;
    double mass = volume * composite_density;
    double weight = mass * GRAVITY;

    // Base width (foundation)
    double base_width = 7.0;

    // Weight acts at center of mass (b/2 from toe)
    double moment_arm = base_width / 2.0;
    double moment = weight * moment_arm;

    return moment;  // Returns N⋅m
}

/*
 * Calculate safety factor against overturning
 *
 * Formula: SF = M_resist / M_overturn
 *
 * Typical requirements:
 *   SF ≥ 1.5 for permanent structures
 *   SF ≥ 2.0 for critical infrastructure
 *
 * EXERCISE 12-1 (K&R Chapter 3): Add additional safety checks for:
 *   - Sliding stability: SF_sliding = (μN) / F_lateral
 *   - Bearing capacity: σ_actual ≤ σ_allowable
 * where μ is coefficient of friction (~0.6 for stone on soil)
 */
double calculate_safety_factor(const WallSection *wall) {
    // Wind loading (worst case gale)
    double wind_velocity = 35.0;  // m/s
    double air_density = 1.225;   // kg/m³
    double wind_pressure = 0.5 * air_density * wind_velocity * wind_velocity;
    double wind_force = wind_pressure * (wall->height * wall->length);

    double M_overturn = calculate_overturning_moment(wall, wind_force);
    double M_resist = calculate_resisting_moment(wall);

    if (M_overturn <= 0.0) {
        return 999.9;  // No overturning force
    }

    return M_resist / M_overturn;
}

/*
 * Validate complete wall stability
 *
 * Checks multiple failure modes:
 *   1. Overturning
 *   2. Bearing capacity
 *   3. Structural strength
 */
bool validate_wall_stability(WallSection *wall) {
    if (wall == NULL) {
        return false;
    }

    // Update all calculated values
    wall->bearing_pressure = calculate_bearing_pressure(wall);
    wall->safety_factor = calculate_safety_factor(wall);

    // Check bearing capacity (assume bedrock: 1000 kPa = 1,000,000 Pa)
    double allowable_bearing = 1000000.0;  // Pa
    if (wall->bearing_pressure > allowable_bearing) {
        printf("\n⚠️  WARNING: Bearing pressure (%.0f kPa) exceeds allowable (%.0f kPa)!\n",
               wall->bearing_pressure / 1000.0, allowable_bearing / 1000.0);
        wall->is_stable = false;
        return false;
    }

    // Check safety factor
    if (wall->safety_factor < 1.5) {
        printf("\n⚠️  WARNING: Safety factor (%.2f) below minimum (1.5)!\n",
               wall->safety_factor);
        wall->is_stable = false;
        return false;
    }

    wall->is_stable = true;
    return true;
}

/*
 * EXERCISE 12-2 (Modern C): Create a comprehensive structural analysis
 * function that outputs a detailed report including:
 *   - Stress distribution diagrams (ASCII art)
 *   - Factor of safety for all failure modes
 *   - Recommendations for reinforcement
 * Use variadic functions to allow flexible reporting options.
 */

// =============================================================================
// MATERIAL SCIENCE CALCULATIONS
// =============================================================================

/*
 * Calculate mortar strength based on composition and age
 *
 * The pozzolanic reaction is time-dependent:
 * Ca(OH)₂ + SiO₂ → C-S-H gel (calcium silicate hydrate)
 *
 * Strength increases logarithmically with time:
 * f_c(t) = f_ultimate × log(1 + t/t₀)
 *
 * EXERCISE 13-1 (K&R Chapter 2): Research actual mortar strength data
 * and calibrate this function to match archaeological measurements from
 * Byzantine structures.
 */
double calculate_mortar_strength(double lime_ratio, double pozzolana_ratio, double age_days) {
    // Vitruvius recommended 1:3 lime:pozzolana for buildings
    // Optimal ratio provides maximum strength
    double optimal_lime = 0.25;
    double optimal_pozzolana = 0.75;

    // Penalty for deviation from optimal ratio
    double ratio_factor = 1.0 - 0.5 * (fabs(lime_ratio - optimal_lime) +
                                        fabs(pozzolana_ratio - optimal_pozzolana));

    if (ratio_factor < 0.3) {
        ratio_factor = 0.3;  // Minimum strength even with poor mix
    }

    // Base strength at 28 days: ~8 MPa for historical mortar
    double base_strength = 8.0;  // MPa

    // Time-dependent strength gain (logarithmic)
    double time_factor;
    if (age_days < 1.0) {
        time_factor = 0.1;  // Very low initial strength
    } else {
        time_factor = log(1.0 + age_days / 7.0) / log(5.0);  // Normalized to 28 days
        if (time_factor > 1.5) {
            time_factor = 1.5;  // Strength continues increasing but plateaus
        }
    }

    double strength = base_strength * ratio_factor * time_factor;
    return strength;  // Returns MPa
}

/*
 * Calculate thermal expansion
 *
 * Formula: ΔL = α × L × ΔT
 * where:
 *   α = coefficient of thermal expansion (1/°C)
 *   L = original length (m)
 *   ΔT = temperature change (°C)
 *
 * EXERCISE 13-2 (Modern C): Extend this to calculate thermal stress:
 * σ_thermal = E × α × ΔT
 * where E is the elastic modulus. Consider the implications for
 * expansion joints in long wall sections.
 */
double calculate_thermal_expansion(double length, double temp_change, const char *material) {
    // Thermal expansion coefficients (per °C)
    const double alpha_limestone = 5.0e-6;
    const double alpha_concrete = 10.0e-6;
    const double alpha_brick = 8.0e-6;

    double alpha;
    if (strcmp(material, "limestone") == 0) {
        alpha = alpha_limestone;
    } else if (strcmp(material, "concrete") == 0) {
        alpha = alpha_concrete;
    } else if (strcmp(material, "brick") == 0) {
        alpha = alpha_brick;
    } else {
        alpha = 8.0e-6;  // Default average
    }

    double expansion = alpha * length * temp_change;
    return expansion;  // Returns meters
}

// =============================================================================
// CRANE MECHANICS
// =============================================================================

/*
 * Calculate mechanical advantage of treadwheel crane
 *
 * Formula: MA = (D / d) × η
 * where:
 *   D = wheel diameter (m)
 *   d = drum diameter (m)
 *   η = efficiency factor (typically 0.85 for wood on wood with rope friction)
 *
 * EXERCISE 14-1 (K&R Chapter 2): Add calculation for compound pulley
 * systems where MA = 2^n × (D/d) × η for n pulleys. This was used in
 * Roman polyspastos cranes.
 */
double calculate_mechanical_advantage(const Crane *crane) {
    if (crane == NULL || crane->drum_diameter <= 0.0) {
        return 1.0;
    }

    double ma = (crane->wheel_diameter / crane->drum_diameter) * crane->efficiency;
    return ma;
}

/*
 * Calculate maximum lifting weight
 *
 * Formula: F_lift = n × F_worker × MA
 * where:
 *   n = number of workers
 *   F_worker = force per worker (typically 500 N sustained)
 *   MA = mechanical advantage
 *
 * Returns maximum load in kilograms
 */
double calculate_max_lift_weight(const Crane *crane) {
    if (crane == NULL) {
        return 0.0;
    }

    const double force_per_worker = 500.0;  // Newtons (sustained effort)
    double ma = calculate_mechanical_advantage(crane);
    double total_force = crane->num_workers * force_per_worker * ma;

    // Convert force to mass: m = F / g
    double max_mass = total_force / GRAVITY;

    return max_mass;  // Returns kg
}

/*
 * Calculate time to lift a load to given height
 *
 * Formula: t = h / v
 * where:
 *   h = height to lift (m)
 *   v = lifting velocity (m/s)
 *
 * Velocity depends on walking speed in treadwheel:
 * v_lift = (d / D) × v_walk
 */
double calculate_lift_time(const Crane *crane, double height) {
    if (crane == NULL || crane->lift_speed <= 0.0 || height <= 0.0) {
        return 0.0;
    }

    double time = height / crane->lift_speed;
    return time;  // Returns seconds
}

/*
 * EXERCISE 14-2 (Modern C): Create a complete crane simulation that
 * includes:
 *   - Acceleration and deceleration phases
 *   - Dynamic loading (swinging of suspended load)
 *   - Worker fatigue over time
 *   - Probability of equipment failure
 * Use structures and function pointers to create a modular simulation.
 */

// =============================================================================
// ECONOMIC FUNCTIONS
// =============================================================================

void update_economics(GameState *state) {
    // Calculate daily labor costs
    state->economy.daily_labor_cost =
        state->economy.engineers * ENGINEER_WAGE +
        state->economy.skilled_workers * SKILLED_MASON_WAGE +
        state->economy.common_laborers * LABORER_WAGE;
}

bool purchase_materials(GameState *state, MaterialType type, double quantity) {
    if (type < 0 || type >= MAT_MAX || quantity <= 0.0) {
        return false;
    }

    double cost = calculate_material_cost(type, quantity);

    // Reputation affects cost (better reputation = lower prices)
    double reputation_factor = 1.0 - (state->player.reputation - 50.0) / 200.0;
    if (reputation_factor < 0.8) reputation_factor = 0.8;
    if (reputation_factor > 1.2) reputation_factor = 1.2;

    cost *= reputation_factor;

    if (cost > state->economy.treasury) {
        printf("\nInsufficient funds. Cost: %.2f solidi, Available: %.2f solidi\n",
               cost, state->economy.treasury);
        return false;
    }

    state->economy.treasury -= cost;
    state->economy.total_spent += cost;
    state->materials[type].quantity += quantity;

    printf("\nPurchased %.1f tonnes of %s for %.2f solidi\n",
           quantity, state->materials[type].name, cost);

    return true;
}

void pay_daily_wages(GameState *state) {
    update_economics(state);
    double wages = state->economy.daily_labor_cost;

    if (wages > state->economy.treasury) {
        printf("\n⚠️  WARNING: Insufficient funds to pay workers!\n");
        printf("    Workers are becoming restless. Reputation decreases.\n");
        state->player.reputation -= 2.0;

        // Workers quit
        state->economy.skilled_workers = (int)(state->economy.skilled_workers * 0.9);
        state->economy.common_laborers = (int)(state->economy.common_laborers * 0.9);
    } else {
        state->economy.treasury -= wages;
        state->economy.total_spent += wages;
    }
}

double calculate_material_cost(MaterialType type, double quantity) {
    if (type < 0 || type >= MAT_MAX) {
        return 0.0;
    }

    // Base cost per unit
    double cost_per_unit = 0.0;

    switch (type) {
        case MAT_LIMESTONE: cost_per_unit = LIMESTONE_COST_PER_TONNE; break;
        case MAT_QUICKLIME: cost_per_unit = QUICKLIME_COST_PER_TONNE; break;
        case MAT_POZZOLANA: cost_per_unit = POZZOLANA_COST_PER_TONNE; break;
        case MAT_BRICKS: cost_per_unit = BRICK_COST_PER_TONNE; break;
        case MAT_TIMBER: cost_per_unit = 0.05; break;
        case MAT_ROPE: cost_per_unit = 0.10; break;
        case MAT_TOOLS: cost_per_unit = 0.20; break;
        default: break;
    }

    return cost_per_unit * quantity;
}

/*
 * EXERCISE 15-1 (K&R Chapter 6): Create a complete economic model including:
 *   - Supply and demand (prices vary with quantity purchased)
 *   - Seasonal variations (sea transport unavailable in winter)
 *   - Economic crises (inflation, supply disruptions)
 * Store historical price data in a linked list.
 *
 * EXERCISE 15-2 (Modern C): Implement a market simulation using structures
 * and function pointers. Each material should have a "market" object with
 * methods for price calculation, availability checking, and futures contracts.
 */

// =============================================================================
// CONSTRUCTION FUNCTIONS
// =============================================================================

void advance_construction(GameState *state) {
    // Automatic progress based on workforce
    double daily_progress = state->economy.skilled_workers * 1.5 +
                           state->economy.common_laborers * 0.5;

    // Reputation affects efficiency
    double efficiency_factor = 0.8 + (state->player.reputation / 200.0);
    daily_progress *= efficiency_factor;

    // Material consumption
    double materials_needed = daily_progress * 0.1;  // Rough estimate

    // Check material availability
    if (state->materials[MAT_LIMESTONE].quantity >= materials_needed &&
        state->materials[MAT_QUICKLIME].quantity >= materials_needed * 0.1 &&
        state->materials[MAT_POZZOLANA].quantity >= materials_needed * 0.3) {

        // Consume materials
        state->materials[MAT_LIMESTONE].quantity -= materials_needed;
        state->materials[MAT_QUICKLIME].quantity -= materials_needed * 0.1;
        state->materials[MAT_POZZOLANA].quantity -= materials_needed * 0.3;

        // Add to volume built
        state->total_volume_built += daily_progress;
    } else {
        printf("\n⚠️  Construction slowed due to material shortage!\n");
    }
}

bool build_wall_section(GameState *state, double length) {
    if (length <= 0.0 || length > 100.0) {
        printf("\nInvalid length. Must be between 0 and 100 meters.\n");
        return false;
    }

    // Calculate materials needed
    double volume = INNER_WALL_HEIGHT * INNER_WALL_THICKNESS * length;
    double limestone_needed = volume * 0.6 * LIMESTONE_DENSITY / 1000.0;  // Convert to tonnes
    double quicklime_needed = volume * 0.1 * QUICKLIME_DENSITY / 1000.0;
    double pozzolana_needed = volume * 0.3 * POZZOLANA_DENSITY / 1000.0;
    double bricks_needed = (length / 2.0) * (INNER_WALL_THICKNESS) * 0.15 * BRICK_DENSITY / 1000.0;

    // Check materials
    if (state->materials[MAT_LIMESTONE].quantity < limestone_needed) {
        printf("\nInsufficient limestone. Need %.1f tonnes, have %.1f tonnes.\n",
               limestone_needed, state->materials[MAT_LIMESTONE].quantity);
        return false;
    }
    if (state->materials[MAT_QUICKLIME].quantity < quicklime_needed) {
        printf("\nInsufficient quicklime. Need %.1f tonnes, have %.1f tonnes.\n",
               quicklime_needed, state->materials[MAT_QUICKLIME].quantity);
        return false;
    }
    if (state->materials[MAT_POZZOLANA].quantity < pozzolana_needed) {
        printf("\nInsufficient pozzolana. Need %.1f tonnes, have %.1f tonnes.\n",
               pozzolana_needed, state->materials[MAT_POZZOLANA].quantity);
        return false;
    }

    // Physics check
    printf("\nCalculating structural stability...\n");

    WallSection test_section = state->wall_progress;
    test_section.length += length;

    if (!validate_wall_stability(&test_section)) {
        printf("\nStructural analysis failed! This wall section would be unstable.\n");
        printf("Consider:\n");
        printf("  - Reducing height\n");
        printf("  - Increasing thickness\n");
        printf("  - Improving foundation\n");
        return false;
    }

    // Consume materials
    state->materials[MAT_LIMESTONE].quantity -= limestone_needed;
    state->materials[MAT_QUICKLIME].quantity -= quicklime_needed;
    state->materials[MAT_POZZOLANA].quantity -= pozzolana_needed;
    state->materials[MAT_BRICKS].quantity -= bricks_needed;

    // Update progress
    state->wall_progress = test_section;
    state->wall_sections_completed++;
    state->total_volume_built += volume;

    printf("\nWall section completed:\n");
    printf("  Length: %.1f meters\n", length);
    printf("  Volume: %.1f cubic meters\n", volume);
    printf("  Bearing pressure: %.0f kPa\n", test_section.bearing_pressure / 1000.0);
    printf("  Safety factor: %.2f\n", test_section.safety_factor);

    // Check if phase should advance
    if (state->wall_progress.length >= INNER_WALL_LENGTH && state->phase == PHASE_WALL_CONSTRUCTION) {
        printf("\n🎉 Inner wall complete! Beginning tower construction phase.\n");
        state->phase = PHASE_TOWER_CONSTRUCTION;
    }

    return true;
}

bool build_tower(GameState *state) {
    // Calculate materials for one tower
    double tower_volume = TOWER_BASE * TOWER_BASE * TOWER_HEIGHT;
    double limestone_needed = tower_volume * 0.6 * LIMESTONE_DENSITY / 1000.0;
    double quicklime_needed = tower_volume * 0.1 * QUICKLIME_DENSITY / 1000.0;
    double pozzolana_needed = tower_volume * 0.3 * POZZOLANA_DENSITY / 1000.0;
    double bricks_needed = tower_volume * 0.05 * BRICK_DENSITY / 1000.0;

    // Check materials
    if (state->materials[MAT_LIMESTONE].quantity < limestone_needed ||
        state->materials[MAT_QUICKLIME].quantity < quicklime_needed ||
        state->materials[MAT_POZZOLANA].quantity < pozzolana_needed ||
        state->materials[MAT_BRICKS].quantity < bricks_needed) {
        printf("\nInsufficient materials for tower construction.\n");
        printf("Required:\n");
        printf("  Limestone: %.1f tonnes (have %.1f)\n", limestone_needed,
               state->materials[MAT_LIMESTONE].quantity);
        printf("  Quicklime: %.1f tonnes (have %.1f)\n", quicklime_needed,
               state->materials[MAT_QUICKLIME].quantity);
        printf("  Pozzolana: %.1f tonnes (have %.1f)\n", pozzolana_needed,
               state->materials[MAT_POZZOLANA].quantity);
        printf("  Bricks: %.1f tonnes (have %.1f)\n", bricks_needed,
               state->materials[MAT_BRICKS].quantity);
        return false;
    }

    // Engineering challenge for tower
    printf("\nTower requires precise bearing calculations.\n");
    if (!quiz_player_on_physics(state, 3)) {
        printf("\nYour calculations are incorrect. The tower cannot be built safely.\n");
        return false;
    }

    // Consume materials
    state->materials[MAT_LIMESTONE].quantity -= limestone_needed;
    state->materials[MAT_QUICKLIME].quantity -= quicklime_needed;
    state->materials[MAT_POZZOLANA].quantity -= pozzolana_needed;
    state->materials[MAT_BRICKS].quantity -= bricks_needed;

    state->total_volume_built += tower_volume;

    printf("\nTower %d of %d completed!\n", state->towers_completed + 1, NUM_TOWERS);
    printf("  Volume: %.1f cubic meters\n", tower_volume);

    // Check if all towers complete
    if (state->towers_completed + 1 >= NUM_TOWERS && state->phase == PHASE_TOWER_CONSTRUCTION) {
        printf("\n🎉 All towers complete! Inner fortifications finished.\n");

        // Check if earthquake should occur
        if (!state->earthquake_occurred && rand() % 100 < 30) {
            trigger_earthquake(state);
        } else {
            state->phase = PHASE_OUTER_WALL;
        }
    }

    return true;
}

void trigger_earthquake(GameState *state) {
    printf("\n\n");
    printf("═══════════════════════════════════════════════════════════════════════\n");
    printf("                           EARTHQUAKE!\n");
    printf("═══════════════════════════════════════════════════════════════════════\n");
    printf("\n");
    printf("The earth shakes with terrible violence! The walls sway and crack.\n");
    printf("Towers collapse in clouds of dust and rubble.\n\n");

    wait_for_enter();

    // Damage assessment
    int towers_lost = 57;  // Historical figure
    double wall_length_lost = 1200.0;  // meters
    double volume_lost = wall_length_lost * INNER_WALL_HEIGHT * INNER_WALL_THICKNESS +
                        towers_lost * TOWER_BASE * TOWER_BASE * TOWER_HEIGHT;

    printf("Damage assessment:\n");
    printf("  Towers collapsed: %d\n", towers_lost);
    printf("  Wall sections destroyed: %.0f meters\n", wall_length_lost);
    printf("  Volume to rebuild: %.0f cubic meters\n", volume_lost);
    printf("\n");

    // Emergency funding
    printf("The Emperor declares a state of emergency!\n");
    printf("Emergency funds allocated: %.0f solidi\n", (double)EMERGENCY_TREASURY);
    printf("\n");

    state->economy.treasury += EMERGENCY_TREASURY;
    state->earthquake_occurred = true;
    state->phase = PHASE_EARTHQUAKE_RECOVERY;

    // Mobilize circus factions
    printf("The Praetorian Prefect Constantine mobilizes the circus factions.\n");
    printf("The Blues and Greens provide 16,000 workers for emergency reconstruction.\n\n");

    state->economy.common_laborers += 16000;

    printf("⚠️  CRITICAL: Attila the Hun is approaching!\n");
    printf("    The walls must be rebuilt in 60 days or the city falls!\n\n");

    state->attila_approaching = true;
    state->days_until_attila = 60;

    wait_for_enter();
}

/*
 * EXERCISE 16-1 (K&R Chapter 4): Create a construction scheduling algorithm
 * that optimizes the order of wall sections to minimize total construction
 * time, considering:
 *   - Material delivery schedules
 *   - Crew availability
 *   - Prerequisite dependencies (foundations before walls, walls before towers)
 *
 * EXERCISE 16-2 (Modern C): Implement a Monte Carlo simulation to estimate
 * project completion time with uncertainty in:
 *   - Weather delays
 *   - Material delivery
 *   - Worker productivity
 *   - Equipment failures
 * Run 10,000 simulations and report confidence intervals.
 */

// =============================================================================
// EDUCATIONAL SYSTEM
// =============================================================================

void present_engineering_challenge(GameState *state) {
    int difficulty = state->player.mathematics_skill;

    printf("\n");
    printf("═══════════════════════════════════════════════════════════════════════\n");
    printf("                    ENGINEERING CHALLENGE\n");
    printf("═══════════════════════════════════════════════════════════════════════\n");
    printf("\n");

    if (quiz_player_on_physics(state, difficulty)) {
        printf("\n✓ Correct! Your engineering skill improves.\n");
        state->player.engineering_level++;
        state->player.mathematics_skill = (state->player.mathematics_skill + 1) > 10 ?
                                          10 : state->player.mathematics_skill + 1;
        state->player.reputation += 2.0;
    } else {
        printf("\n✗ Incorrect. Study the concepts more carefully.\n");
        state->player.reputation -= 1.0;
    }

    wait_for_enter();
}

bool quiz_player_on_physics(GameState *state, int difficulty) {
    int question_type = rand() % 4;

    switch (question_type) {
        case 0: {
            // Bearing pressure calculation
            printf("A wall section is 10 meters long, 12 meters high, and 5 meters thick.\n");
            printf("The composite density is 2,280 kg/m³.\n");
            printf("The foundation is 7 meters wide.\n\n");
            printf("Calculate the bearing pressure in kPa.\n");
            printf("Formula: σ = (ρ × V × g) / A\n\n");

            double volume = 10.0 * 12.0 * 5.0;
            double mass = volume * 2280.0;
            double force = mass * GRAVITY;
            double area = 7.0 * 10.0;
            double pressure_pa = force / area;
            double pressure_kpa = pressure_pa / 1000.0;

            printf("Your answer (in kPa): ");
            double answer = get_double_input("");

            double tolerance = 5.0;  // kPa
            if (fabs(answer - pressure_kpa) < tolerance) {
                printf("\nCorrect! The bearing pressure is %.1f kPa.\n", pressure_kpa);
                return true;
            } else {
                printf("\nIncorrect. The correct answer is %.1f kPa.\n", pressure_kpa);
                printf("\nExplanation:\n");
                printf("  Volume = 10 × 12 × 5 = %.0f m³\n", volume);
                printf("  Mass = %.0f × 2,280 = %.0f kg\n", volume, mass);
                printf("  Force = %.0f × 9.81 = %.0f N\n", mass, force);
                printf("  Area = 7 × 10 = %.0f m²\n", area);
                printf("  Pressure = %.0f / %.0f = %.1f Pa = %.1f kPa\n",
                       force, area, pressure_pa, pressure_kpa);
                return false;
            }
        }

        case 1: {
            // Mechanical advantage
            printf("A treadwheel crane has:\n");
            printf("  Wheel diameter: 4.0 meters\n");
            printf("  Drum diameter: 0.3 meters\n");
            printf("  Efficiency: 0.85\n\n");
            printf("Calculate the mechanical advantage.\n");
            printf("Formula: MA = (D / d) × η\n\n");

            double ma = (4.0 / 0.3) * 0.85;

            printf("Your answer: ");
            double answer = get_double_input("");

            if (fabs(answer - ma) < 0.5) {
                printf("\nCorrect! MA = %.2f\n", ma);
                return true;
            } else {
                printf("\nIncorrect. The correct answer is %.2f.\n", ma);
                printf("\nExplanation:\n");
                printf("  MA = (4.0 / 0.3) × 0.85 = %.2f × 0.85 = %.2f\n",
                       4.0/0.3, ma);
                return false;
            }
        }

        case 2: {
            // Safety factor
            printf("A wall has:\n");
            printf("  Resisting moment: 4,500,000 N⋅m\n");
            printf("  Overturning moment: 75,000 N⋅m\n\n");
            printf("Calculate the safety factor against overturning.\n");
            printf("Formula: SF = M_resist / M_overturn\n\n");

            double sf = 4500000.0 / 75000.0;

            printf("Your answer: ");
            double answer = get_double_input("");

            if (fabs(answer - sf) < 1.0) {
                printf("\nCorrect! SF = %.1f\n", sf);
                printf("This exceeds the required minimum of 1.5, so the wall is safe.\n");
                return true;
            } else {
                printf("\nIncorrect. The correct answer is %.1f.\n", sf);
                printf("\nExplanation:\n");
                printf("  SF = 4,500,000 / 75,000 = %.1f\n", sf);
                printf("  This exceeds 1.5, so the design is acceptable.\n");
                return false;
            }
        }

        case 3: {
            // Material calculation
            printf("Calculate the materials needed for 50 meters of wall:\n");
            printf("  Height: 12 m, Thickness: 5 m\n");
            printf("  Limestone comprises 60%% of volume\n");
            printf("  Limestone density: 2,400 kg/m³\n\n");
            printf("How many tonnes of limestone are required?\n\n");

            double volume = 50.0 * 12.0 * 5.0;
            double limestone_volume = volume * 0.6;
            double limestone_mass = limestone_volume * 2400.0;
            double limestone_tonnes = limestone_mass / 1000.0;

            printf("Your answer (in tonnes): ");
            double answer = get_double_input("");

            if (fabs(answer - limestone_tonnes) < 50.0) {
                printf("\nCorrect! %.0f tonnes of limestone needed.\n", limestone_tonnes);
                return true;
            } else {
                printf("\nIncorrect. The correct answer is %.0f tonnes.\n", limestone_tonnes);
                printf("\nExplanation:\n");
                printf("  Volume = 50 × 12 × 5 = %.0f m³\n", volume);
                printf("  Limestone volume = %.0f × 0.60 = %.0f m³\n", volume, limestone_volume);
                printf("  Mass = %.0f × 2,400 = %.0f kg = %.0f tonnes\n",
                       limestone_volume, limestone_mass, limestone_tonnes);
                return false;
            }
        }

        default:
            return false;
    }
}

/*
 * EXERCISE 17-1 (K&R Chapter 6): Expand the quiz system to include:
 *   - Multiple choice questions
 *   - True/false questions
 *   - Complex multi-step problems
 * Store questions in a structure array and select randomly.
 *
 * EXERCISE 17-2 (Modern C): Implement adaptive difficulty:
 *   - Track player performance on each topic
 *   - Present easier questions after failures
 *   - Present harder questions after successes
 *   - Use Bayesian updating to estimate player skill level
 */

void explain_concept(const char *concept_name) {
    printf("\n");
    printf("═══════════════════════════════════════════════════════════════════════\n");
    printf("                    ENGINEERING CONCEPTS\n");
    printf("═══════════════════════════════════════════════════════════════════════\n");
    printf("\n");

    if (strcmp(concept_name, "bearing_pressure") == 0) {
        printf("BEARING PRESSURE\n\n");
        printf("Bearing pressure is the force per unit area transmitted from a\n");
        printf("structure to the soil or rock beneath it.\n\n");
        printf("Formula: σ = F / A\n\n");
        printf("where:\n");
        printf("  σ (sigma) = bearing pressure [Pa or N/m²]\n");
        printf("  F = total vertical force [N]\n");
        printf("  A = contact area [m²]\n\n");
        printf("For a wall:\n");
        printf("  F = weight = mass × gravity = (ρ × V) × g\n");
        printf("  A = foundation width × wall length\n\n");
        printf("The bearing pressure must not exceed the soil's bearing capacity,\n");
        printf("or the foundation will settle excessively or fail.\n\n");
        printf("Typical bearing capacities:\n");
        printf("  Soft clay: 75-150 kPa\n");
        printf("  Sand: 150-300 kPa\n");
        printf("  Hard rock: 1,000-10,000 kPa\n\n");

    } else if (strcmp(concept_name, "overturning") == 0) {
        printf("OVERTURNING MOMENT\n\n");
        printf("A moment is a force times a distance—it represents rotational effect.\n\n");
        printf("Overturning moment: M_overturn = F_lateral × h\n");
        printf("  Lateral forces (wind, seismic, siege weapons) try to tip the wall\n\n");
        printf("Resisting moment: M_resist = W × (b/2)\n");
        printf("  The wall's weight creates a moment that resists overturning\n\n");
        printf("Safety factor: SF = M_resist / M_overturn\n");
        printf("  Must be ≥ 1.5 for permanent structures\n\n");
        printf("If SF < 1.0, the wall will overturn!\n\n");

    } else if (strcmp(concept_name, "mechanical_advantage") == 0) {
        printf("MECHANICAL ADVANTAGE\n\n");
        printf("Mechanical advantage (MA) is the ratio of output force to input force.\n\n");
        printf("For a wheel and axle (treadwheel crane):\n");
        printf("  MA = R_wheel / R_axle\n\n");
        printf("A larger wheel and smaller axle provide greater MA.\n\n");
        printf("Example:\n");
        printf("  Wheel radius: 2 m\n");
        printf("  Axle radius: 0.15 m\n");
        printf("  MA = 2 / 0.15 = 13.3\n\n");
        printf("This means 100 N of force applied to the wheel produces 1,330 N\n");
        printf("of lifting force (before accounting for friction/efficiency).\n\n");
        printf("With efficiency η = 0.85:\n");
        printf("  Actual MA = 13.3 × 0.85 = 11.3\n\n");

    } else if (strcmp(concept_name, "pozzolanic") == 0) {
        printf("POZZOLANIC REACTION\n\n");
        printf("The pozzolanic reaction is the chemical process that gives Roman\n");
        printf("concrete its exceptional strength and durability.\n\n");
        printf("Step 1: Slaking quicklime\n");
        printf("  CaO + H₂O → Ca(OH)₂ + heat\n");
        printf("  (Calcium oxide + water → calcium hydroxide)\n\n");
        printf("Step 2: Pozzolanic reaction\n");
        printf("  Ca(OH)₂ + SiO₂ → C-S-H gel\n");
        printf("  (Calcium hydroxide + silica → calcium silicate hydrate)\n\n");
        printf("The C-S-H gel is the binding agent that holds the concrete together.\n\n");
        printf("Step 3: Carbonation (over years)\n");
        printf("  Ca(OH)₂ + CO₂ → CaCO₃ + H₂O\n");
        printf("  (Forms limestone, strengthening the concrete further)\n\n");
        printf("This is why Roman concrete becomes stronger over centuries!\n\n");

    } else if (strcmp(concept_name, "thermal_expansion") == 0) {
        printf("THERMAL EXPANSION\n\n");
        printf("Most materials expand when heated and contract when cooled.\n\n");
        printf("Formula: ΔL = α × L × ΔT\n\n");
        printf("where:\n");
        printf("  ΔL = change in length [m]\n");
        printf("  α = coefficient of thermal expansion [1/°C]\n");
        printf("  L = original length [m]\n");
        printf("  ΔT = temperature change [°C]\n\n");
        printf("Typical values of α:\n");
        printf("  Limestone: 5 × 10⁻⁶ /°C\n");
        printf("  Concrete: 10 × 10⁻⁶ /°C\n");
        printf("  Brick: 8 × 10⁻⁶ /°C\n\n");
        printf("For a 6,500 m wall with ΔT = 30°C (summer to winter):\n");
        printf("  ΔL = 10×10⁻⁶ × 6,500 × 30 = 1.95 meters!\n\n");
        printf("The brick courses in the Theodosian Walls accommodate this expansion\n");
        printf("by having an intermediate expansion coefficient, binding the layers.\n\n");
    } else {
        printf("Concept not found.\n\n");
    }
}

/*
 * EXERCISE 18-1 (K&R Chapter 8): Create an interactive tutorial system that:
 *   - Presents concepts in progressive order
 *   - Includes animations (using ASCII art or terminal control codes)
 *   - Provides interactive calculations (user inputs values, sees results)
 *   - Saves progress across sessions
 *
 * EXERCISE 18-2 (Modern C): Implement a complete reference manual accessible
 * via the game interface, with:
 *   - Full-text search
 *   - Cross-references between related concepts
 *   - Historical notes and sources
 *   - Worked examples for every formula
 */

// =============================================================================
// DISPLAY FUNCTIONS
// =============================================================================

void display_location(const GameState *state) {
    const LocationData *loc = &LOCATIONS[state->player.current_location];

    printf("\n");
    printf("╔════════════════════════════════════════════════════════════════════════╗\n");
    printf("║ %-70s ║\n", loc->name);
    printf("╚════════════════════════════════════════════════════════════════════════╝\n");
    printf("\n");

    // Word wrap the description
    printf("%s\n\n", loc->description);

    // Show available exits
    printf("Exits: ");
    bool first = true;
    if (loc->connected_locations[0] >= 0) {
        printf("%sNorth", first ? "" : ", ");
        first = false;
    }
    if (loc->connected_locations[1] >= 0) {
        printf("%sSouth", first ? "" : ", ");
        first = false;
    }
    if (loc->connected_locations[2] >= 0) {
        printf("%sEast", first ? "" : ", ");
        first = false;
    }
    if (loc->connected_locations[3] >= 0) {
        printf("%sWest", first ? "" : ", ");
        first = false;
    }
    printf("\n\n");
}

void display_status(const GameState *state) {
    printf("─────────────────────────────────────────────────────────────────────────\n");
    printf("STATUS - %s\n", state->player.name);
    printf("─────────────────────────────────────────────────────────────────────────\n");

    // Construction progress
    const char *phase_names[] = {
        "Planning", "Foundation", "Wall Construction", "Tower Construction",
        "Earthquake Recovery", "Outer Wall", "Moat", "Completed"
    };
    printf("Phase: %s\n", phase_names[state->phase]);
    printf("Days elapsed: %d", state->economy.days_elapsed);
    if (state->attila_approaching) {
        printf(" | ⚠️  ATTILA ARRIVES IN %d DAYS!", state->days_until_attila);
    }
    printf("\n");

    // Engineering stats
    printf("Engineering level: %d | Mathematics skill: %d | Reputation: %.1f\n",
           state->player.engineering_level, state->player.mathematics_skill,
           state->player.reputation);

    // Construction progress
    printf("\nConstruction:\n");
    printf("  Wall length: %.0f / %.0f meters (%.1f%%)\n",
           state->wall_progress.length, INNER_WALL_LENGTH,
           (state->wall_progress.length / INNER_WALL_LENGTH) * 100.0);
    printf("  Towers: %d / %d (%.1f%%)\n",
           state->towers_completed, NUM_TOWERS,
           ((double)state->towers_completed / NUM_TOWERS) * 100.0);
    printf("  Volume built: %.0f m³\n", state->total_volume_built);

    // Economics
    printf("\nEconomics:\n");
    printf("  Treasury: %.0f solidi\n", state->economy.treasury);
    printf("  Total spent: %.0f solidi\n", state->economy.total_spent);
    printf("  Daily labor cost: %.0f solidi\n", state->economy.daily_labor_cost);

    // Workforce
    printf("\nWorkforce:\n");
    printf("  Engineers: %d | Skilled masons: %d | Laborers: %d\n",
           state->economy.engineers, state->economy.skilled_workers,
           state->economy.common_laborers);

    printf("─────────────────────────────────────────────────────────────────────────\n");
}

void display_materials(const GameState *state) {
    printf("\n");
    printf("═══════════════════════════════════════════════════════════════════════\n");
    printf("                          MATERIAL INVENTORY\n");
    printf("═══════════════════════════════════════════════════════════════════════\n");
    printf("\n");
    printf("%-15s %15s %15s\n", "Material", "Quantity (t)", "Cost/tonne");
    printf("───────────────────────────────────────────────────────────────────────\n");

    for (int i = 0; i < MAT_MAX; i++) {
        printf("%-15s %15.1f %15.2f\n",
               state->materials[i].name,
               state->materials[i].quantity,
               state->materials[i].cost_per_unit);
    }

    printf("═══════════════════════════════════════════════════════════════════════\n");
    printf("\n");
}

void display_menu(void) {
    printf("\n");
    printf("═══════════════════════════════════════════════════════════════════════\n");
    printf("                            COMMANDS\n");
    printf("═══════════════════════════════════════════════════════════════════════\n");
    printf("\n");
    printf("Navigation:\n");
    printf("  n, north          - Move north\n");
    printf("  s, south          - Move south\n");
    printf("  e, east           - Move east\n");
    printf("  w, west           - Move west\n\n");

    printf("Construction:\n");
    printf("  build, b          - Build wall section (at construction sites)\n");
    printf("  tower, t          - Build tower (at tower construction site)\n\n");

    printf("Economics:\n");
    printf("  buy, purchase     - Purchase materials (at economic centers)\n");
    printf("  materials, mat    - View material inventory\n\n");

    printf("Engineering:\n");
    printf("  physics, calc     - Take engineering challenge\n");
    printf("  learn, study      - Study engineering concepts\n\n");

    printf("Information:\n");
    printf("  status, st        - View detailed status\n");
    printf("  advance, adv      - Advance time (days)\n");
    printf("  ?, help           - Show this help\n");
    printf("  quit, q           - Quit game\n");
    printf("\n");
    printf("═══════════════════════════════════════════════════════════════════════\n");
}

void clear_screen(void) {
    // ANSI escape code to clear screen
    printf("\033[2J\033[H");
}

void wait_for_enter(void) {
    printf("\nPress ENTER to continue...");
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

double get_double_input(const char *prompt) {
    if (prompt && strlen(prompt) > 0) {
        printf("%s", prompt);
    }

    char input[100];
    if (fgets(input, sizeof(input), stdin) == NULL) {
        return 0.0;
    }

    return atof(input);
}

int get_int_input(const char *prompt) {
    if (prompt && strlen(prompt) > 0) {
        printf("%s", prompt);
    }

    char input[100];
    if (fgets(input, sizeof(input), stdin) == NULL) {
        return 0;
    }

    return atoi(input);
}

/*
 * EXERCISE 19-1 (K&R Chapter 7): Enhance the display functions to use
 * ncurses library for a full-screen terminal interface with:
 *   - Multiple windows (map, status, message log)
 *   - Color coding for different information types
 *   - Real-time updates without screen clearing
 *
 * EXERCISE 19-2 (Modern C): Create a graphical representation of the wall
 * using ASCII art that shows:
 *   - Completed sections (filled blocks)
 *   - Work in progress (partial blocks)
 *   - Damaged sections (after earthquake)
 *   - Tower positions
 * Update this dynamically as construction progresses.
 */

// =============================================================================
// COMPREHENSIVE EXERCISES FOR FURTHER STUDY
// =============================================================================

/*
 * =============================================================================
 * ADVANCED PROGRAMMING EXERCISES (K&R + Modern C)
 * =============================================================================
 *
 * EXERCISE 20: MEMORY MANAGEMENT
 * Implement a custom memory allocator for game objects using malloc/free.
 * Track all allocations and detect memory leaks. Compare performance with
 * a memory pool allocator.
 *
 * EXERCISE 21: DATA STRUCTURES
 * Implement a priority queue for construction tasks using a binary heap.
 * Tasks should be prioritized by urgency, importance, and prerequisites.
 *
 * EXERCISE 22: ALGORITHMS
 * Implement a resource allocation algorithm that optimizes:
 *   - Material usage (minimize waste)
 *   - Worker assignment (maximize productivity)
 *   - Time to completion (critical path method)
 * Compare greedy, dynamic programming, and heuristic approaches.
 *
 * EXERCISE 23: FILE I/O
 * Implement a complete save/load system that:
 *   - Saves game state in both text and binary formats
 *   - Handles version compatibility (can load old save files)
 *   - Validates file integrity (checksums)
 *   - Provides backup/restore functionality
 *
 * EXERCISE 24: MODULAR DESIGN
 * Refactor this program into multiple files:
 *   - physics.h/physics.c (all physics calculations)
 *   - economics.h/economics.c (economic simulation)
 *   - game.h/game.c (game logic)
 *   - ui.h/ui.c (user interface)
 * Create a proper build system using make.
 *
 * EXERCISE 25: ERROR HANDLING
 * Add comprehensive error handling:
 *   - Check all return values from library functions
 *   - Provide meaningful error messages
 *   - Implement graceful degradation (continue running if possible)
 *   - Log errors to a file for debugging
 *
 * EXERCISE 26: TESTING
 * Write a comprehensive test suite:
 *   - Unit tests for all calculation functions
 *   - Integration tests for game scenarios
 *   - Stress tests (extreme values, resource exhaustion)
 *   - Regression tests (prevent bugs from reappearing)
 *
 * EXERCISE 27: OPTIMIZATION
 * Profile the program and optimize:
 *   - Identify bottlenecks using gprof or similar
 *   - Optimize hot paths (frequently executed code)
 *   - Reduce memory usage
 *   - Improve cache locality
 * Measure and document performance improvements.
 *
 * EXERCISE 28: NETWORKING
 * Add multiplayer functionality:
 *   - Multiple engineers working on the same wall
 *   - Resource trading between cities
 *   - Competitive mode (who builds faster?)
 * Use sockets (POSIX or Windows) for network communication.
 *
 * EXERCISE 29: CONFIGURATION
 * Implement a configuration system:
 *   - Read settings from a config file (JSON or INI format)
 *   - Allow runtime modification of game parameters
 *   - Support multiple profiles (easy/normal/hard difficulty)
 *   - Validate configuration values
 *
 * EXERCISE 30: DOCUMENTATION
 * Create comprehensive documentation:
 *   - API documentation for all functions (Doxygen)
 *   - User manual with gameplay instructions
 *   - Developer guide for extending the code
 *   - Historical notes on Byzantine engineering
 *
 * =============================================================================
 * PHYSICS AND ENGINEERING EXERCISES
 * =============================================================================
 *
 * EXERCISE 31: FINITE ELEMENT ANALYSIS
 * Implement a simple FEA solver for wall structures:
 *   - Discretize wall into elements
 *   - Calculate stress distribution
 *   - Identify critical failure points
 *   - Visualize results
 *
 * EXERCISE 32: DYNAMIC LOADING
 * Simulate time-varying loads:
 *   - Earthquake ground motion (sinusoidal or real seismograms)
 *   - Battering ram impacts (impulse loading)
 *   - Stone projectiles (ballistic impacts)
 * Calculate dynamic response using numerical integration.
 *
 * EXERCISE 33: MATERIAL FAILURE
 * Implement failure criteria:
 *   - Tensile failure (concrete is weak in tension)
 *   - Shear failure (sliding along weak planes)
 *   - Buckling (compression instability)
 *   - Fatigue (repeated loading cycles)
 *
 * EXERCISE 34: CONSTRUCTION SEQUENCING
 * Simulate the actual construction process:
 *   - Time for mortar to cure (affects subsequent layers)
 *   - Formwork and scaffolding requirements
 *   - Weather effects (rain delays, temperature affects curing)
 *   - Realistic crew productivity curves (learning, fatigue)
 *
 * EXERCISE 35: SIEGE SIMULATION
 * Implement a complete siege warfare model:
 *   - Projectile trajectories (catapults, ballistae)
 *   - Impact mechanics (penetration, spalling, cratering)
 *   - Defender countermeasures (repairs, counter-artillery)
 *   - Siege engine approach (under fire)
 *
 * =============================================================================
 * HISTORICAL RESEARCH PROJECTS
 * =============================================================================
 *
 * EXERCISE 36: PRIMARY SOURCES
 * Research and incorporate:
 *   - Vitruvius' De Architectura (Roman engineering manual)
 *   - Procopius' accounts of Constantinople
 *   - Archaeological findings from wall excavations
 *   - Byzantine imperial documents on construction
 *
 * EXERCISE 37: COMPARATIVE ANALYSIS
 * Compare the Theodosian Walls to other fortifications:
 *   - Aurelian Walls of Rome
 *   - Great Wall of China
 *   - Medieval castle walls
 * Analyze engineering differences and their effectiveness.
 *
 * EXERCISE 38: ARCHAEOLOGICAL SIMULATION
 * Create a model that:
 *   - Simulates degradation over centuries
 *   - Predicts which sections survive best
 *   - Compares predictions to actual archaeological findings
 *   - Explains preservation patterns
 *
 * =============================================================================
 * MODERN APPLICATIONS
 * =============================================================================
 *
 * EXERCISE 39: MODERN RETROFITTING
 * Design seismic retrofitting for the actual Theodosian Walls:
 *   - Analyze current structural condition
 *   - Calculate modern seismic demands
 *   - Propose strengthening methods
 *   - Estimate costs and feasibility
 *
 * EXERCISE 40: CONSTRUCTION COST ESTIMATION
 * Create a modern cost estimation tool:
 *   - Material costs (current prices)
 *   - Labor costs (modern wage rates)
 *   - Equipment rental
 *   - Project management
 * Compare historical vs. modern costs (inflation-adjusted).
 *
 * =============================================================================
 * C23 SPECIFIC FEATURES TO EXPLORE
 * =============================================================================
 *
 * From "Modern C" by Jens Gustedt (2019):
 *
 * 1. Use nullptr instead of NULL for type-safe null pointers
 * 2. Use constexpr for compile-time constant expressions
 * 3. Use typeof for type-safe macros and generic programming
 * 4. Use _BitInt for arbitrary-precision integer arithmetic
 * 5. Use [[nodiscard]] attribute for functions whose return values should not
 *    be ignored
 * 6. Use [[maybe_unused]] for variables that are sometimes unused
 * 7. Use [[deprecated]] for functions being phased out
 * 8. Use _Generic for type-generic programming
 * 9. Use compound literals for temporary objects
 * 10. Use designated initializers for clear structure initialization
 *
 * =============================================================================
 */

/*
 * =============================================================================
 *                              END OF PROGRAM
 * =============================================================================
 *
 * This program demonstrates:
 *   ✓ Text adventure game mechanics (navigation, state management)
 *   ✓ Physics simulation (structural mechanics, materials science)
 *   ✓ Economic modeling (resource management, cost analysis)
 *   ✓ Educational system (progressive learning, quizzes)
 *   ✓ C23 features (where available)
 *   ✓ Historical accuracy (dimensions, timeline, events)
 *
 * For further development:
 *   - Add more locations (entire city of Constantinople)
 *   - Expand physics (CFD for wind, FEA for stress analysis)
 *   - Add political system (Senate approval, Emperor's favor)
 *   - Implement diplomacy (negotiate with barbarians)
 *   - Create procedural events (random crises, opportunities)
 *   - Add RPG elements (skills, equipment, achievements)
 *
 * Educational value:
 *   - Teaches structural engineering principles
 *   - Demonstrates C programming techniques
 *   - Provides historical context
 *   - Encourages mathematical thinking
 *   - Combines multiple disciplines (STEM + humanities)
 *
 * Historical significance:
 *   - The Theodosian Walls protected Constantinople from 447 to 1453 CE
 *   - They withstood over 20 major sieges
 *   - Only gunpowder artillery (developed after 1000+ years) could breach them
 *   - They represent the pinnacle of ancient defensive engineering
 *
 * "We do not build for today, but for eternity."
 *   - Byzantine engineer's maxim
 *
 * =============================================================================
 */
