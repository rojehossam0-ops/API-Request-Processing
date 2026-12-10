CS212 Course Project - API Request Processing Simulator

Overview
--------
This project is a console-based C++ application that simulates how an
application handles API requests in an online-shopping context. Instead of
real network calls, the program models request management using custom,
manually implemented data structures:

* EndpointList (Singly Linked List) to manage service definitions.
* RequestQueue (FIFO Queue) to queue incoming requests.
* FailedStack (LIFO Stack) to store failed requests for retry.
* RequestBST (Binary Search Tree) to index requests by ID.

Additionally, the application includes an Insertion Sort algorithm to sort
requests by ID and a Binary Search algorithm to locate them.

Team Members
------------
* Nouran Mohamed Mahmoud (200080876): Queue Module & FIFO Processing
* Youssef Rabee (200071994): Driver Function & Validation
* Mohamed Shibl (200071955): Singly Linked List Module & Endpoints
* Mohamed Nader Ali (200082543): Stack Module & LIFO Retry
* Hanin Omar (200065819): Testing, Test Cases & Documentation
* Retaj Hossam Hanafy (200065526): BST Module, Sorting & Binary Search

Project Structure
-----------------
CS212_Project/
|
|-- README.txt
|-- Source_Code/
|   |-- main.cpp
|   |-- (Any additional .cpp implementation files, if the code is split
|   |    into separate modules)
|   |-- (Any corresponding .h header files)
|-- Report/
|   |-- API Doc.docx / project_report.pdf
|-- Screenshots/
|   |-- (Labeled console execution outputs)
|-- Tests/
    |-- test_cases.txt
    |-- (Optional sample inputs)

Note:
The exact source files depend on how the final code is organized. If all
classes and functions are implemented in main.cpp, that file is sufficient.
If the implementation is divided into multiple .cpp and .h files, include
all of those files in Source_Code/. Header files (.h) are included by the
.cpp files and should not be listed as separate compilation inputs.

Prerequisites
-------------
* Any C++ compiler supporting C++11 or later
* Visual Studio (recommended) or a terminal with g++

How to Compile and Run
----------------------

Option A: Using Visual Studio (Recommended)
1. Open Visual Studio and select "Open a project or solution".
2. Open the project/solution containing the files in Source_Code/.
3. Make sure every .cpp implementation file is included in the project.
   Header files (.h) should be included in the project as well, but they are
   not compiled separately.
4. Ensure the build configuration is set to Debug or Release (x86 or x64).
5. Press F5 or click "Local Windows Debugger" to build and run.

Option B: Using Terminal (g++)
1. Open your terminal.
2. Navigate to the Source_Code/ directory:
   cd CS212_Project/Source_Code

3. Compile all C++ implementation files in the directory:
   g++ -std=c++11 -Wall -Wextra -o simulator *.cpp

   This command works whether the project contains only main.cpp or several
   .cpp files. The *.cpp pattern includes all .cpp implementation files in
   Source_Code/. Do not add .h files to the command; they are included through
   #include directives.

4. Run the executable:
   Linux/macOS: ./simulator
   Windows:     simulator.exe

If the project uses source files in subdirectories, update the compile command
to include those paths as well. Make sure each .cpp file is compiled only once.

Testing Notes
-------------
The project report describes tests covering normal, boundary, empty, and
invalid input scenarios (T01-T18). To verify the main workflow:

* Run Option 3 (Show Endpoints) to see the preloaded auth and payment endpoints.
* Use Option 4 (Add Request) to queue new requests, such as an auth request.
* Use Option 5 (Process Next Request) to simulate request processing and
  failure tracking in the stack.
* Use Option 7 (Show Failed Requests) to inspect failed requests.
* Use Option 8 (Retry Last Failed Request) to move the latest failed request
  back to the queue after its endpoint becomes active.

Project Scope
-------------
This is an educational simulator only. It does not send real HTTP requests,
connect to an online store or Visa, process card details, or perform payments.