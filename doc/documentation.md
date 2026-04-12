ARCADE - Developer Documentation
How to implement new Games and Graphics Libraries

This document explains the architecture of the Arcade project and provides a step-by-step guide to developing new, fully compatible Game and Display libraries.

The Arcade project relies on dynamic library loading (.so files) at runtime using dlopen. This allows developers to add new games or graphical APIs without modifying or recompiling the Core program.

1. Project Architecture Overview

To create a compatible library, you must interact with the shared interfaces located in the include/ directory:

    Types.hpp: Contains all shared enumerations and structures (Key, Colors, Cell, MouseEvent, etc.).

    IDisplayModule.hpp: The abstract interface that all graphical libraries must inherit and implement.

    IGameModule.hpp: The abstract interface that all game libraries must inherit and implement.

Every library must be compiled as a shared object (-shared -fPIC) and expose specific C-style entry points (extern "C") so the Core can instantiate them.


2. Creating a Graphical Library (Display Module)

A graphical module acts as a "bridge" between the Core/Games and a specific graphical API (e.g., SDL2, SFML, NCurses, OpenGL).
Step 2.1: Inherit from IDisplayModule

Create a class (e.g., MyCustomDisplay) that publicly inherits from Arcade::IDisplayModule.

You must implement the following pure virtual methods:

```
namespace Arcade {
    class MyCustomDisplay : public IDisplayModule {
    public:
        // Window management
        void init(const std::string& title) override;
        void close() override;
        bool isOpen() const override;
        void clear() override;
        void display() override;

        // Drawing primitives
        void drawRect(float x1, float y1, float x2, float y2, Color color) override;
        void drawText(const std::string& text, float x, float y, Color color, const std::string& fontPath, float size) override;
        
        // The main grid drawing function (used by games to render the map/entities)
        void drawGrid(const std::vector<Cell>& grid, int width, int height, 
                      float x1, float y1, float x2, float y2,
                      int highlightX, int highlightY, Color highlightColor) override;

        // Input handling
        std::vector<Key> getKeys() override;
        std::vector<MouseEvent> getMouseEvents() override;
        std::string getTextInput() override;
    };
}

```

Step 2.2: Implement the Entry Points

At the end of your .cpp file, you must provide the C-linkage functions that the Core expects in order to load your library:

```
extern "C" {
    // Returns a pointer to a newly allocated instance of your display class
    Arcade::IDisplayModule* createDisplay() {
        return new Arcade::MyCustomDisplay();
    }

    // Safely deletes the instance
    void destroyDisplay(Arcade::IDisplayModule* display) {
        delete display;
    }
}

```
3. Creating a Game Library (Game Module)

A game module contains the game loop logic, the entity management, and issues rendering requests to the provided Display Module.
Step 3.1: Inherit from IGameModule

Create a class (e.g., MyCustomGame) that publicly inherits from Arcade::IGameModule.
You must implement these methods:

```
namespace Arcade {
    class MyCustomGame : public IGameModule {
    public:
        // Lifecycle
        void init() override;
        void close() override;
        
        // Game Loop
        void update(float deltaTime, const std::vector<Key>& keys) override;
        void render(IDisplayModule& display) override;
        void onMouseEvent(const MouseEvent& event) override;

        // State & Score
        bool isGameOver() const override;
        bool hasWon() const override;
        int getScore() const override;
        std::string getName() const override;

        // Assets (Optional)
        const unsigned char* getMusicData() const override;
        unsigned int getMusicSize() const override;
    };
}

```

Step 3.2: The render Method

Games are completely display-agnostic. In your render method, you receive a reference to the IDisplayModule. You must build a std::vector<Arcade::Cell> grid and send it to the display:

```
void MyCustomGame::render(Arcade::IDisplayModule& display) {
    std::vector<Arcade::Cell> grid;
    
    // Fill the grid based on your internal map
    // Cell struct contains: character (for ncurses), colors, and optional image data
    
    display.drawGrid(grid, _width, _height, 0.1f, 0.1f, 0.9f, 0.9f, -1, -1, Arcade::Colors::Black);
}

```

Step 3.3: Embed your assets & Implement Entry Points

To maintain portability, this Arcade system embeds assets directly into the .so file. Generate C-arrays of your images using xxd (or your CMake pipeline) and pass them via the Cell::imageData pointer.

At the end of your game's .cpp file, implement the C entry points:

```
extern "C" {
    // Create game instance
    Arcade::IGameModule* createGame() {
        return new Arcade::MyCustomGame();
    }

    // Destroy game instance
    void destroyGame(Arcade::IGameModule* game) {
        delete game;
    }

    // Provide the Core with a preview image for the main menu
    void getPreviewData(const unsigned char** data, unsigned int* size) {
        // PREVIEW_IMAGE_DATA and PREVIEW_IMAGE_SIZE are embedded arrays
        *data = Arcade::PREVIEW_IMAGE_DATA;
        *size = Arcade::PREVIEW_IMAGE_SIZE;
    }
}

```
4. Compilation and Integration

Once your source code is ready, you must compile it as a shared library (.so).

If you are using CMake (recommended for this project):
Add your new library to the CMakeLists.txt file located at the root of the project:

# Example for a new game
add_library(arcade_mygame SHARED src/games/mygame/mygame.cpp)
set_target_properties(arcade_mygame PROPERTIES PREFIX "")

# Example for a new display library (e.g., Vulkan)
add_library(arcade_vulkan SHARED src/graphicals/Vulkan/VulkanDisplay.cpp)
set_target_properties(arcade_vulkan PROPERTIES PREFIX "")
target_link_libraries(arcade_vulkan vulkan)

```
Compile using:
cmake -B build
cmake --build build -j
```
5. Execution

Place your resulting .so files (e.g., arcade_mygame.so or arcade_vulkan.so) into the ./lib/ directory.
Run the Core with a default display library:
```
./arcade ./lib/arcade_sdl2.so
```

The Core will automatically parse the ./lib/ directory at startup, detect createGame or createDisplay symbols using dlsym, and seamlessly add your new libraries to the main menu !