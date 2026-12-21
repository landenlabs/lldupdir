//-------------------------------------------------------------------------------------------------
//
//  lldupdir      May-2026       Dennis Lang
//
//  Find duplicate files - similar to lldup but faster for parallel dir paths. 
//
//-------------------------------------------------------------------------------------------------
//
// Author: Dennis Lang - 2026
// https://landenlabs.com/
//
//  
//
// ----- License ----
//
// Copyright (c) 2026 Dennis Lang
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies
// of the Software, and to permit persons to whom the Software is furnished to do
// so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS
// FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR
// COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
// IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
// CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

// 4291 - No matching operator delete found
#pragma warning( disable : 4291 )
#define _CRT_SECURE_NO_WARNINGS

#define VERSION "v6.12.15"

// Project files
#include "ll_stdhdr.hpp"
#include "signals.hpp"
#include "parseutil.hpp"
#include "directory.hpp"
#include "command.hpp"
#include "dupscan.hpp"


#include <fstream>
#include <iostream>
#include <vector>
#include <regex>
#include <exception>

using namespace std;

// Helper types
typedef unsigned int uint;

// ---------------------------------------------------------------------------
// Dive into directories, locate files.
static size_t InspectFiles(Command& command, const lstring& dirname) {
    Directory_files directory(dirname);
    lstring fullname;

    size_t fileCount = 0;

    struct stat filestat;
    try {
        if (stat(dirname, &filestat) == 0 && S_ISREG(filestat.st_mode)) {
            fileCount += command.add(dirname);
            return fileCount;
        }
    } catch (const exception& ignore) {
        // Probably a pattern, let directory scan do its magic.
    }

    while (!Signals::aborted &&  directory.more()) {
        directory.fullName(fullname);
        if (directory.is_directory()) {
            fileCount += InspectFiles(command, fullname);
        } else if (fullname.length() > 0) {
            fileCount += command.add(fullname);
        }
    }

    return fileCount;
}

// ---------------------------------------------------------------------------
void showHelp(const char* arg0) {
    const char* helpMsg = "  Dennis Lang " VERSION " (landenlabs.com) " __DATE__ "\n\n"
        "_p_Des: 'Find duplicate files by comparing length, hash value and optional name. \n"
        "_p_Use: lldupdir [options] directories...   or  files\n"
        "\n"
        "_p_Options (only first unique characters required, options can be repeated): \n"
        "\n"
        "\n"
        //    "   -invert           ; Invert test output "
        "   -_y_includeItem=<filePattern>   ; -inc=*.java \n"
        "   -_y_excludeItem=<filePattern>   ; -exc=*.bat -exc=dir1 \n"
        "   _p_Note: Capitalized _Y_I_X_nclude/_Y_E_X_xclude for full path pattern \n"
#ifdef HAVE_WIN
        "   _p_Note: Escape directory slash on windows \n"
        "   -_y_IncludePath=<pathPattern>   ; -Inc=*\\\\code\\\\*.java \n"
        "   -_y_ExcludePath=<pathPattern>   ; -Exc=*\\\\x64\\\\* -Exe=*\\\\build\\\\* \n"
#else
        "   -_y_IncludePath=<pathPattern>   ; -Inc=*/code/*.java \n"
        "   -_y_ExcludePath=<pathPattern>   ; -Exc=*/bin/* -Exe=*/build/* \n"
#endif
        "\n"
        "   -_y_regex                       ; Use regex pattern not DOS pattern \n"
        "   NOTE - Default DOS pattern converts * to .*, . to [.] and ? to . \n "
        "          If using -_y_regex specify before pattern options\n"
        "   Example to ignore all dot directories and files: \n"
        "          -_y_regex -_y_exclude=\"[.].*\" \n"
        "\n"
        "   -verbose \n"
        "   -quiet \n"

        "\n"
        "_p_Options (default show only duplicates):\n"
        "   -_y_showAll            ; Compare all files for matching hash \n"
        "   -_y_showDiff           ; Show files that differ\n"
        "   -_y_showMiss           ; Show missing files \n"
        "   -_y_hideDup            ; Don't show duplicate files  \n"
        "   -_y_showAbs            ; Show absolute file paths  \n"
        "   -_y_showProgress       ; Show progress  \n"
        "   -_y_summary            ; Only show final summary, no file matches  \n"

        "   -_y_preDup=<text>      ; Prefix before duplicates, default nothing  \n"
        "   -_y_preDiff=<text>     ; Prefix before differences, default: \"!= \"  \n"
        "   -_y_preMiss=<text>     ; Prefix before missing, default: \"--  \" \n"
        "   -_y_postDivider=<text> ; Divider for dup and diff, def: \"__\\n\"  \n"
        "   -_y_separator=<text>   ; Separator, def: \", \"  \n"
        "   -_y_ignoreCase         ; Used with include/exclude patterns  \n"
        "\n"
        "_p_Options (when scanning two directories, dup if names and hash match) :\n"
        "   -_y_simple                      ; Show files no prefix or separators \n"
        "   -_y_log=[first|second]          ; Only show 1st or 2nd file for Dup or Diff \n"
        "   -_y_no                          ; DryRun, show delete but don't do delete \n"
        "   -_y_delete=[first|second|both]  ; If dup or diff, delete 1st, 2nd or both files \n"
        "   -_y_link                        ; Hard link duplicates \n"
        "   -_y_threads                     ; Compute file hashes in threads \n"
        "\n"
        "_p_Options when using -_y_all\n"
        "        Default compares all files for matching length and hash value\n"
        "   -_y_all                         ; Find all matches by hash value, ignore name \n"
        "   -_y_ignoreExtn                  ; With -justName, also ignore extension \n"
        "   -_y_delDupPat=pathPat           ; If dup   delete if pattern match, use -showabs \n"
        "   -_y_justName                    ; Match name only, not contents \n"

        //        "   -ignoreHardlinks   ; \n"
        //        "   -ignoreSoftlinks    ; \n"
        "\n"
        "_p_Examples: \n"
        "  Find file matches by name and hash value (_P_fastest with only 2 dirs_X_) \n"
        "   lldupdir  dir1 dir2/subdir  \n"
        "   lldupdir  -_y_showMiss -_y_showDiff dir1 dir2/subdir  \n"
        "   lldupdir  -_y_hideDup -_y_showMiss -_y_showDiff dir1 dir2/subdir  \n"
#ifdef HAVE_WIN
        "   lldupdir -_y_Exc=*\\\\.git  -_y_exc=*.exe -_y_exc=*.zip -_y_hideDup -_y_showMiss   dir1 dir2/subdir  \n"
        "   lldupdir -_y_exc=.git -_y_exc=.cs -_y_exc=*.exe -_y_exc=*.zip -_y_hideDup -_y_showMiss   dir1 dir2/subdir  \n"
#else
        "   lldupdir -_y_Exc=\\*/.git -_y_exc=\\*.exe -_y_hideDup -_y_showMiss   dir1 dir2/subdir  \n"
        "   lldupdir -_y_exc=.git -_y_exc=\\*.exe -_y_hideDup -_y_showMiss   dir1 dir2/subdir  \n"
#endif
        "\n"
        "  Find matches by matching hash value, slower than directory pairing (above) \n"
        "   lldupdir  -_y_all  dir1 \n"
        "   lldupdir  -_y_all  dir1   dir2/subdir   dir3 \n"
#ifdef HAVE_WIN
        "   lldupdir  -_y_all -_y_delDupPat=*\\\\dir3\\\\*  dir1   dir3 \n"
#else
        "   lldupdir  -_y_all -_y_delDupPat='*/dir3/*'  dir1   dir3 \n"
#endif
   
#ifdef HAVE_WIN
        "   lldupdir -all -verbose . | findstr /R '^[0-9];' | sed -E 's/^[0-9]+;/del /' > deldup.bat"
#else
        "   lldupdir -all -verbose . | grep -E '^[0-9]+;' | sed -E 's/^[0-9]+;/rm /' > deldup.csh"
#endif
        "\n"
        "  Change how output appears \n"
        "   lldupdir  -_y_sep=\" /  \"  dir1 dir2/subdir dir3\n"
        "\n"
        "\n";

    std::cerr << Colors::colorize("\n_W_") << arg0 << Colors::colorize(helpMsg);
}

//-------------------------------------------------------------------------------------------------
// Get current date/time, format is YYYY-MM-DD.HH:mm:ss
const std::string currentDateTime(time_t& now) {
    now = time(0);
    struct tm tstruct;
    char buf[80];
    tstruct = *localtime(&now);
    // Visit http://en.cppreference.com/w/cpp/chrono/c/strftime
    strftime(buf, sizeof(buf), "%Y-%m-%d.%X", &tstruct);
    return buf;
}

// ---------------------------------------------------------------------------
int main(int argc, char* argv[]) {
    Signals::init();
    ParseUtil parser;
    DupFiles dupFiles;
    Command* commandPtr = &dupFiles;
    StringList extraDirList;

    if (argc == 1) {
        showHelp(argv[0]);
    } else {
        bool doParseCmds = true;
        string endCmds = "--";
        for (int argn = 1; argn < argc; argn++) {
            if (*argv[argn] == '-' && doParseCmds) {
                lstring argStr(argv[argn]);
                Split cmdValue(argStr, "=", 2);
                if (cmdValue.size() == 2) {
                    lstring cmd = cmdValue[0];
                    lstring value = cmdValue[1];
                    
                    // cmd always starts with '-'; only strip a dash for the "--name=value" form,
                    // otherwise "-exc" becomes "exc" and cmd+1 below reads "xc".
                    if (cmd.length() > 2 && cmd[1] == '-')
                        cmd.erase(0, 1);   // allow -- prefix on commands
                    
                    const char* cmdName = cmd + 1;
                    switch (*cmdName) {
                     case 'd':   // delete=None|First|Second|Both
                        if (parser.validOption("deleteFile", cmdName, false)) {
                            if (!Command::getFileTypes(commandPtr->deleteFiles, value)) {
                                parser.showUnknown(argStr);
                                std::cerr << "Valid delete types are: first, second or both\n";
                            }
                        } else 
                            parser.validPattern(commandPtr->delDupPathPatList, value, "delDupPat", cmdName);
                        break;
                    case 'e':   // -excludeItem=<patFile>
                        parser.validPattern(commandPtr->excludeFilePatList, value, "excludeItem", cmdName);
                        break;
                    case 'E':   // -ExcludePath=<patPath>
                        parser.validPattern(commandPtr->excludePathPatList, value, "ExcludePath", cmdName);
                        break;
                    case 'i':   // -includeItem=<patFile>
                        parser.validPattern(commandPtr->includeFilePatList, value, "includeItem", cmdName);
                        break;
                    case 'I':   // -IncludePath=<patPath>
                        parser.validPattern(commandPtr->includePathPatList, value, "IncludePath", cmdName);
                        break;
                    case 'l':   // log=First|Second   def=Both
                        if (parser.validOption("log", cmd + 1)) {
                            if (!Command::getFileTypes(commandPtr->showFiles, value)) {
                                parser.showUnknown(argStr);
                                std::cerr << "Valid log types are: first, second or both\n";
                            }
                        }
                        break;
                    case 'p':
                        if (parser.validOption("postDivider", cmdName, false)) {
                            commandPtr->postDivider = ParseUtil::convertSpecialChar(value);
                        } else if (parser.validOption("preDivider", cmdName, false)) {
                            commandPtr->preDivider = ParseUtil::convertSpecialChar(value);
                        } else if (parser.validOption("preDuplicate", cmdName, false)) {
                            commandPtr->preDup = ParseUtil::convertSpecialChar(value);
                        } else if (parser.validOption("preDiffer", cmdName, false)) {
                            commandPtr->preDiff = ParseUtil::convertSpecialChar(value);
                        } else if (parser.validOption("preMissing", cmdName)) {
                            commandPtr->preMissing = ParseUtil::convertSpecialChar(value);
                        }
                        break;
                    case 's':
                        if (parser.validOption("separator", cmdName)) {
                            commandPtr->separator = ParseUtil::convertSpecialChar(value);
                        }
                        break;

                    default:
                        parser.showUnknown(argStr);
                        break;
                    }
                } else {
                    const char* cmdName = argStr + 1;
                    if (argStr.length() > 2 && *cmdName == '-')
                        cmdName++;  // allow -- prefix on commands
                    switch (*cmdName) {
                    case 'a':
                        if (parser.validOption("all", cmdName)) {
                            commandPtr->sameName = false;
                            commandPtr->allFiles = true;
                        }
                        break;
                    case 'f': // duplicated files
                        if (parser.validOption("files", cmdName)) {
                            commandPtr = &dupFiles.share(*commandPtr);
                        }
                        break;
                    case 'h':
                        if (parser.validOption("help", cmdName, false)) {
                            showHelp(argv[0]);
                            return 0;
                        } else if (parser.validOption("hideDup", cmdName)) {
                            commandPtr->showSame = false;
                        }
                        break;
                    case 'i':
                        if (parser.validOption("invert", cmdName, false)) {
                            commandPtr->invert = true;
                        } else if (parser.validOption("ignoreExtn", cmdName, false) || parser.validOption("ie", cmdName, false)) {
                            commandPtr->ignoreExtn = true;
                        } else if (parser.validOption("ignoreCase", cmdName, false) || parser.validOption("ic", cmdName, false)) {
                            parser.ignoreCase = true;
                        } else {
                            parser.reportError(cmdName, "invert or ignoreExtn or ignoreCase");
                        }
                        break;
                    case 'j':
                        commandPtr->justName = parser.validOption("justName", cmdName);
                        break;
                    case 'l':
                        commandPtr->hardlink = parser.validOption("link", cmdName);
                        break;
                    case 'n':   // no action, dry-run
                        std::cerr << "DryRun enabled\n";
                        commandPtr->dryRun = true;
                        break;
                    case 'r':   // -regex
                        parser.unixRegEx = parser.validOption("regex", cmdName);
                        break;
                    case 's':
                        if (parser.validOption("showAll", cmdName, false)) {
                            commandPtr->showSame = commandPtr->showDiff = commandPtr->showMiss = true;
                        } else if (parser.validOption("showDiff", cmdName, false)) {
                            commandPtr->showDiff = true;
                        } else if (parser.validOption("showMiss", cmdName, false)) {
                            commandPtr->showMiss = true;
                        } else if (parser.validOption("showSame", cmdName, false)) {
                            commandPtr->showSame = true;        // default
                        } else if (parser.validOption("showAbs", cmdName, false)) {
                            commandPtr->showAbsPath = true;
                        } else if (parser.validOption("sameName", cmdName, false)) {
                            commandPtr->sameName = true;
                        } else if (parser.validOption("simple", cmdName, false)) {
                            commandPtr->preDup = commandPtr->preDiff = "";
                            commandPtr->separator = " ";
                            commandPtr->postDivider = "\n";
                        } else if (parser.validOption("summary", cmdName, false)) {
                            commandPtr->summary = true;
                        } else if (parser.validOption("showProgress", cmdName)) {
                            commandPtr->showProgress = true;
                        }
                        break;
                    case 't':
                        if (parser.validOption("threads", cmdName)) {
                            commandPtr->useThreads = true;
                        }
                        break;
                    case 'q':
                        if (parser.validOption("quiet", cmdName)) {
                            commandPtr->quiet++;
                            commandPtr->showSame = commandPtr->showFile = commandPtr->showDiff = commandPtr->showMiss = false;
                        }
                        break;
                    case 'v':
                        if (parser.validOption("verbose", cmdName)) {
                            commandPtr->verbose = true;
                        }
                        break;
                    case '-':
                        break;
                    case '?':
                        showHelp(argv[0]);
                        return 0;
                    default:
                        parser.showUnknown(argStr);
                        break;
                    }

                    if (endCmds == argv[argn]) {
                        doParseCmds = false;
                    }
                }
            }  else {
                // Collect extra arguments for scanning below.
                extraDirList.push_back(argv[argn]);
            }
        }

        // -summary: discard all match output (written to stdout), keep counts, actions and summary (stderr).
        if (commandPtr->summary)
            std::cout.rdbuf(nullptr);

        unsigned level = 0;
        time_t startT;
        currentDateTime(startT);
        
        if (commandPtr->quiet < 2)
            std::cerr << Colors::colorize("\n_G_ +Start ") << currentDateTime(startT) << Colors::colorize("_X_\n");

        if (commandPtr->begin(extraDirList)) {

            if (parser.patternErrCnt == 0 && parser.optionErrCnt == 0 && extraDirList.size() != 0) {
                if (commandPtr->ignoreExtn || !commandPtr->sameName || commandPtr->allFiles) {
                    if (commandPtr->deleteFiles != Command::None && commandPtr->delDupPathPatList.empty()) {
                        Colors::showError("Use -delDupPat=<pattern> instead of -delete=first|second");
                        return 0;
                    }
                }
                
                if (extraDirList.size() == 1 && extraDirList[0] == "-") {
                    string filePath;
                    while (std::getline(std::cin, filePath)) {
                         size_t fileCnt = InspectFiles(*commandPtr, filePath);
                         if (commandPtr->quiet < 1)
                            std::cerr << "  Files Checked=" << fileCnt << std::endl;
                    }
                } else if (commandPtr->ignoreExtn || !commandPtr->sameName || commandPtr->allFiles) {
                    for (auto const& filePath : extraDirList) {
                        size_t fileCnt = InspectFiles(*commandPtr, filePath);
                        if (commandPtr->quiet < 1)
                            std::cerr << "  Files Checked=" << fileCnt << std::endl;
                    }
                } else if (extraDirList.size() == 2) {
                    DupScan dupScan(*commandPtr);
                    StringSet nextDirList;
                    nextDirList.insert("");
                  
                    while (!Signals::aborted && dupScan.findDuplicates(level, extraDirList, nextDirList)) {
                        level++;
                        if (commandPtr->showProgress) {
                            std::cerr << Colors::colorize("_G_ +Levels=") << level
                                << " Dup=" << commandPtr->sameCnt
                                << " Diff=" << commandPtr->diffCnt
                                << " Miss=" << commandPtr->missCnt
                                << " Skip=" << commandPtr->skipCnt
                                << " Files=" << commandPtr->sameCnt + commandPtr->diffCnt + commandPtr->missCnt + commandPtr->skipCnt
                                << Colors::colorize("_X_\n");
                        }
                    }

                    dupScan.done();
                }
            }

            commandPtr->end();
        }

        if (commandPtr->quiet < 2)
            std::cerr << Colors::colorize("_G_ +Levels=") << level
                << " Dup=" << commandPtr->sameCnt
                << " Diff=" << commandPtr->diffCnt
                << " Miss=" << commandPtr->missCnt
                << " Skip=" << commandPtr->skipCnt
                << " Files=" << commandPtr->sameCnt + commandPtr->diffCnt + commandPtr->missCnt + commandPtr->skipCnt
                << Colors::colorize("_X_\n");

        if (commandPtr->quiet < 2 && commandPtr->hardlink) {
            DirUtil::LinkCnts linkCnts = DirUtil::getLinkCnts();
            std::cerr << Colors::colorize(linkCnts.failed != 0 ? "_R_" : (linkCnts.completed != 0 ? "_G_" : "_Y_"))
                << " +Links Completed=" << linkCnts.completed;
            if (linkCnts.already != 0) std::cerr << " Already=" << linkCnts.already;
            if (linkCnts.failed != 0) std::cerr << " Failed=" << linkCnts.failed;
            std::cerr << Colors::colorize("_X_\n");
        }
            
        time_t endT;
        if (commandPtr->quiet < 2) {
            currentDateTime(endT);
            std::cerr << Colors::colorize("_G_ +End ")
                << currentDateTime(endT)
                << ", Elapsed "
                << std::difftime(endT, startT)
                << Colors::colorize(" (sec)_X_\n");
        }
    }

    return 0;
}
