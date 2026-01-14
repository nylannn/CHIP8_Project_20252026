##
## Auto Generated makefile by CodeLite IDE
## any manual changes will be erased      
##
## Debug
ProjectName            :=CHIP8_Project_20252026
ConfigurationName      :=Debug
WorkspaceConfiguration :=Debug
WorkspacePath          :="D:/00 - Leo Dossiers/Document/Cours 3A/CHIP8_Project_20252026"
ProjectPath            :="D:/00 - Leo Dossiers/Document/Cours 3A/CHIP8_Project_20252026/CHIP8_Project_20252026"
IntermediateDirectory  :=../build-$(WorkspaceConfiguration)/CHIP8_Project_20252026
OutDir                 :=$(IntermediateDirectory)
CurrentFileName        :=
CurrentFilePath        :=
CurrentFileFullPath    :=
User                   :=NOUHOUANG
Date                   :=14/01/2026
CodeLitePath           :="C:/Program Files/CodeLite"
MakeDirCommand         :=mkdir
LinkerName             :=C:/msys64/mingw64/bin/g++.exe
SharedObjectLinkerName :=C:/msys64/mingw64/bin/g++.exe -shared -fPIC
ObjectSuffix           :=.o
DependSuffix           :=
PreprocessSuffix       :=.i
IncludeSwitch          :=-I
LibrarySwitch          :=-l
OutputSwitch           :=-o 
LibraryPathSwitch      :=-L
PreprocessorSwitch     :=-D
SourceSwitch           :=-c 
OutputDirectory        :=D:/00 - Leo Dossiers/Document/Cours 3A/CHIP8_Project_20252026/build-$(WorkspaceConfiguration)/bin
OutputFile             :=..\build-$(WorkspaceConfiguration)\bin\$(ProjectName).exe
Preprocessors          :=
ObjectSwitch           :=-o 
ArchiveOutputSwitch    := 
PreprocessOnlySwitch   :=-E
ObjectsFileList        :=$(IntermediateDirectory)/ObjectsList.txt
PCHCompileFlags        :=
RcCmpOptions           := 
RcCompilerName         :=C:/msys64/mingw64/bin/windres.exe
LinkOptions            :=  -lmingw32 -lSDL2main -lSDL2
IncludePath            :=  $(IncludeSwitch). $(IncludeSwitch). $(IncludeSwitch)/usr/include/SDL2 $(IncludeSwitch)./libprovided_2025/include 
IncludePCH             := 
RcIncludePath          := 
Libs                   := $(LibrarySwitch)mingw32 $(LibrarySwitch)SDL2main $(LibrarySwitch)SDL2 $(LibrarySwitch)provided 
ArLibs                 :=  "mingw32" "SDL2main" "SDL2" "provided" 
LibPath                := $(LibraryPathSwitch). $(LibraryPathSwitch)./libprovided_2025/lib/mingw64 

##
## Common variables
## AR, CXX, CC, AS, CXXFLAGS and CFLAGS can be overridden using an environment variable
##
AR       := C:/msys64/mingw64/bin/ar.exe -r
CXX      := C:/msys64/mingw64/bin/g++.exe
CC       := C:/msys64/mingw64/bin/gcc.exe
CXXFLAGS :=  -gdwarf-2 -O0 -Wall $(Preprocessors)
CFLAGS   :=  -gdwarf-2 -O0 -Wall $(Preprocessors)
ASFLAGS  := 
AS       := C:/msys64/mingw64/bin/as.exe


##
## User defined environment variables
##
CodeLiteDir:=C:\Program Files\CodeLite
Objects0=$(IntermediateDirectory)/src_cpu.c$(ObjectSuffix) $(IntermediateDirectory)/src_ram.c$(ObjectSuffix) $(IntermediateDirectory)/src_main.c$(ObjectSuffix) 



Objects=$(Objects0) 

##
## Main Build Targets 
##
.PHONY: all clean PreBuild PrePreBuild PostBuild MakeIntermediateDirs
all: MakeIntermediateDirs $(OutputFile)

$(OutputFile): $(IntermediateDirectory)/.d $(Objects) 
	@if not exist "$(IntermediateDirectory)" $(MakeDirCommand) "$(IntermediateDirectory)"
	@echo "" > $(IntermediateDirectory)/.d
	@echo $(Objects0)  > $(ObjectsFileList)
	$(LinkerName) $(OutputSwitch)$(OutputFile) @$(ObjectsFileList) $(LibPath) $(Libs) $(LinkOptions)

MakeIntermediateDirs:
	@if not exist "$(IntermediateDirectory)" $(MakeDirCommand) "$(IntermediateDirectory)"
	@if not exist "$(OutputDirectory)" $(MakeDirCommand) "$(OutputDirectory)"

$(IntermediateDirectory)/.d:
	@if not exist "$(IntermediateDirectory)" $(MakeDirCommand) "$(IntermediateDirectory)"

PreBuild:


##
## Objects
##
$(IntermediateDirectory)/src_cpu.c$(ObjectSuffix): src/cpu.c 
	$(CC) $(SourceSwitch) "D:/00 - Leo Dossiers/Document/Cours 3A/CHIP8_Project_20252026/CHIP8_Project_20252026/src/cpu.c" $(CFLAGS) $(ObjectSwitch)$(IntermediateDirectory)/src_cpu.c$(ObjectSuffix) $(IncludePath)
$(IntermediateDirectory)/src_cpu.c$(PreprocessSuffix): src/cpu.c
	$(CC) $(CFLAGS) $(IncludePath) $(PreprocessOnlySwitch) $(OutputSwitch) $(IntermediateDirectory)/src_cpu.c$(PreprocessSuffix) src/cpu.c

$(IntermediateDirectory)/src_ram.c$(ObjectSuffix): src/ram.c 
	$(CC) $(SourceSwitch) "D:/00 - Leo Dossiers/Document/Cours 3A/CHIP8_Project_20252026/CHIP8_Project_20252026/src/ram.c" $(CFLAGS) $(ObjectSwitch)$(IntermediateDirectory)/src_ram.c$(ObjectSuffix) $(IncludePath)
$(IntermediateDirectory)/src_ram.c$(PreprocessSuffix): src/ram.c
	$(CC) $(CFLAGS) $(IncludePath) $(PreprocessOnlySwitch) $(OutputSwitch) $(IntermediateDirectory)/src_ram.c$(PreprocessSuffix) src/ram.c

$(IntermediateDirectory)/src_main.c$(ObjectSuffix): src/main.c 
	$(CC) $(SourceSwitch) "D:/00 - Leo Dossiers/Document/Cours 3A/CHIP8_Project_20252026/CHIP8_Project_20252026/src/main.c" $(CFLAGS) $(ObjectSwitch)$(IntermediateDirectory)/src_main.c$(ObjectSuffix) $(IncludePath)
$(IntermediateDirectory)/src_main.c$(PreprocessSuffix): src/main.c
	$(CC) $(CFLAGS) $(IncludePath) $(PreprocessOnlySwitch) $(OutputSwitch) $(IntermediateDirectory)/src_main.c$(PreprocessSuffix) src/main.c

##
## Clean
##
clean:
	$(RM) -r $(IntermediateDirectory)


