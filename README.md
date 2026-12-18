
# Chess

This project was started with two objectives: First, to give me a venue to practice my C++, since my career is more management focused now. Second, to play around with chess algorithms until they are skilled enough to beat my grandfather's old electronic chessboard. To keep dependencies on anything outside the standard library to a minimum, it is a text-based terminal application. 

## Development Approach

- Any new capabilities are driven by a feature test. This does NOT mean adding the feature test after the capability is added, but rather creating a failing feature test, skipping it until the implementation is in place, then unskipping it to watch it pass. Has been referred to in industry as Acceptance Test Driven Development (ATDD)
- Lower abstraction tests are only added if the logic is complex enough to warrant it, thus allowing the architecture some room to flex without needing to modify tests as much. 
- A preference towards object-oriented architecture, rather than a functional programming archtiecture. (think Haskell)
- C++ was selected both for the author's personal familiarity as well as efficient performance potential.
## Prerequisites

* A C++ compiler supporting **C++23** (is provided through the XCode prerequisite)
* XCode, as this is the only current means of building this repo. 

## Supported Platforms

- Currently only tested on MacOS, 
- The C++ source code itself depends on no outside products, except for Catch.hpp for testing, which is freely redistributed here, so should be easily built by gcc, clang, or MSVC if you wanted to try. However bear in mind, it does use C++23 features, so your compiler will need to be able to support that. 

## Building from Source

- Clone from https://github.com/f508del/Chess.git
* Open the provided xcodeproj file in XCode
- Click the Build button for each Scheme "ChessApp" and "TestChess"


## Usage

Run the compiled executable from your terminal:

```

cd <pathToWorkspace>/Chess.app/Contents/MacOS
./Chess
```

## Project Structure

```text
├── ProductionCode/   # The Production code
    ├──Application    # The code specific to the high level application assembly
    ├──Domain         # The modelling and core logic of governing a chess game
    ├──External       # The UX-specific adapters, in this case terminal input/output
    ├──ExternalApi    # The API boundary between the core domain logic and the UX specific adapters
    ├──RandomAi       # A sample, basic algorithm that chooses random Chess moves, built against the external API
    ├──Toolkit        # Low-level, reusable bits that are not specific to the concept of playing Chess.
├── Tests/            # Tests at various levels of abstraction
    ├──ExternalSystemTests    # Tests against any interesting logic from the External folder
    ├──FeatureAcceptanceTests # Tests against the end to end features, from terminal input to external-facing output
    ├──TestInfrastructure     # Wrappers and harnesses to allow FeatureAcceptanceTests
    ├──UnitTests              # Tests against specific lower level aspects, such as individual classes or algorithms in Domain.
└── README.md
```

## Running Tests

Easily done within XCode by selecting the "TestChess" scheme, and clicking the build button. 
## Contributing

Up to this point, the author would prefer to have this as a personal project, however in the interest of learning and gaining skills, bug reports and recommended improvements are welcome. 

## License

This project is licensed as under the MIT license (https://mit-license.org/)
