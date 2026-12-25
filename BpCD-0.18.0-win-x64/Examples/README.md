# BpCD examples

Copy one example to a writable folder. Use **File → Open Folder** to open that copy, including its `Super Global` dependencies. Each example has its own entry point.

| Folder | Try this |
| --- | --- |
| `CPP/Hello` | Open `Hello.cpp`, follow the execution wires from `main` into `OnReady` and change the delay. |
| `CS/Hello` | Open `Hello.cs` and follow the named result of `TestFunctionCS` into `SuperGlobal.Find_Int`. |
| `CPP/SeaBattle` | Open `AI.cpp` and explore `makeMove` in **View → Full View**. Building the Visual Studio project requires the MSVC v143 tools and a Windows SDK. |

In either Hello example, drag a number onto the text input of **Print String**. Choose the suggested converter or cancel. **Ctrl + Z** undoes the insertion. **Ctrl + B** checks and writes the source. Previous versions go to `BpCD_Cache/BAK Files`.
