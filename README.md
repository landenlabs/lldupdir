<table border="0">
  <tr>
    <td>
      <!-- VERSION -->v6.12.15<br>
      <!-- DATE -->21-Dec-2026<br>
      Win & MacOS<br>
      <a href="https://landenlabs.com">Home</a>
    </td>
    <td>
      <a href="https://landenlabs.com">
        <img src="screens/landen_labs_300.webp" width="300" alt="LanDen Labs">
      </a>
    </td>
  </tr>
</table>

# lldupdir
### Find duplicate files and optionally delete them.

[![Build status](https://github.com/landenlabs/lldupdir/actions/workflows/build.yml/badge.svg)](https://github.com/landenlabs/lldupdir/actions/workflows/build.yml)
[![License: Apache 2.0](https://img.shields.io/badge/License-Apache%202.0-blue.svg)](llcommon/LICENSE)
![Language](https://img.shields.io/badge/language-C%2B%2B17-blue.svg)
![Platform](https://img.shields.io/badge/platform-macOS%20%7C%20Windows-lightgrey.svg)

### Builds
* OSX(M3)      Provided Xcode project
* Windows/DOS  Provided Visual Studio solution
 
### Visit home website
[https://landenlabs.com](https://landenlabs.com)

### Description

C++ v17 code to build either a windows/dos or Mac/Linux command line tool 
that can scan directories for duplicate files using a hash code comparison. 


**LLDupDir** has to modes to locate duplicates.
* Search two parallel directory tree structures for files with the same name, length and file contents hash value.
* Search one or many files and directories and compare hashed file content value, 
optionally matching file name with or without extension. 

The fastest search is when comparing two paralley directory tress.

<pre>
lldupdir -showAll  dir1 dir2
</pre>

The slower is to compute the file content hash value for all files
and report which are identical. 
<pre>
lldupdir -all -showAll dir1
or
lldupdir -all -showAll dir1 dir2 dir3 
</pre>

### Dependencies and acknowledgements 

The code contains two file hashing algorithms.
Default is [xxHash64](http://cyan4973.github.io/xxHash/) (`xxhash64.hpp`), a fast
non-cryptographic hash by Stephan Brumme, based on Yann Collet's xxHash design.
<pre>
// xxhash64.h
// Copyright (c) 2016 Stephan Brumme. All rights reserved.
// see http://create.stephan-brumme.com/disclaimer.html
</pre>

The alternate algorithm is a bundled MD5 implementation (`md5.cpp` / `md5.hpp`).

* [llcommon](https://github.com/landenlabs/llcommon) - shared LanDen Labs utility library (git submodule)


### Help Banner:
<pre>

lldupdir  Dennis Lang <!-- VERSION -->v6.12.15

Des: 'Find duplicate files by comparing length, hash value and optional name.
Use: lldupdir [options] directories...   or  files

Options (only first unique characters required, options can be repeated):

   -includeItem=&lt;filePattern>   ; -inc=*.java
   -excludeItem=&lt;filePattern>   ; -exc=*.bat -exc=dir1
   Note: Capitalized Include/Exclude for full path pattern
   Note: Escape directory slash on windows
   -IncludePath=&lt;pathPattern>   ; -Inc=*\\code\\*.java
   -ExcludePath=&lt;pathPattern>   ; -Exc=*\\x64\\* -Exe=*\\build\\*

   -regex                       ; Use regex pattern not DOS pattern
   NOTE - Default DOS pattern converts * to .*, . to [.] and ? to .
           If using -regex specify before pattern options
   Example to ignore all dot directories and files:
          -regex -exclude="[.].*"

   -verbose
   -quiet

Options (default show only duplicates):
   -showAll            ; Compare all files for matching hash
   -showDiff           ; Show files that differ
   -showMiss           ; Show missing files
   -hideDup            ; Don't show duplicate files
   -showAbs            ; Show absolute file paths
   -showProgress       ; Show progress
   -summary            ; Only show final summary, no file matches
   -preDup=&lt;text>      ; Prefix before duplicates, default nothing
   -preDiff=&lt;text>     ; Prefix before differences, default: "!= "
   -preMiss=&lt;text>     ; Prefix before missing, default: "--  "
   -postDivider=&lt;text> ; Divider for dup and diff, def: "__\n"
   -separator=&lt;text>   ; Separator, def: ", "
   -ignoreCase         ; Used with include/exclude patterns

Options (when scanning two directories, dup if names and hash match) :
   -simple                      ; Show files no prefix or separators
   -log=[first|second]          ; Only show 1st or 2nd file for Dup or Diff
   -no                          ; DryRun, show delete but don't do delete
   -delete=[first|second|both]  ; If dup or diff, delete 1st, 2nd or both files
   -link                        ; Hard link duplicates
   -threads                     ; Compute file hashes in threads

Options (when comparing one dir or 3 or more directories)
        Default compares all files for matching length and hash value
   -justName                    ; Match duplicate name only, not contents
   -ignoreExtn                  ; With -justName, also ignore extension
   -all                         ; Find all matches, ignore name
   -delDupPat=pathPat           ; If dup   delete if pattern match, use -showabs

Examples:
  Find file matches by name and hash value (fastest with only 2 dirs)
   lldupdir  dir1 dir2/subdir
   lldupdir  -showMiss -showDiff dir1 dir2/subdir
   lldupdir  -hideDup -showMiss -showDiff dir1 dir2/subdir
   lldupdir -Exc=*\\.git  -exc=*.exe -exc=*.zip -hideDup -showMiss   dir1 dir2/subdir
   lldupdir -exc=.git -exc=.cs -exc=*.exe -exc=*.zip -hideDup -showMiss   dir1 dir2/subdir

  Find file matches by matching hash value, slower than above, 1 or three or more dirs
   lldupdir  -all  dir1
   lldupdir  -all  dir1   dir2/subdir   dir3
   lldupdir  -all -delDupPat='*/dir3/*'  dir1   dir3
   lldupdir -all -verbose . | grep -E '^[0-9]+;' | sed -E 's/^[0-9]+;/rm /' > deldup.csh

  Change how output appears
   lldupdir  -sep=" /  "  dir1 dir2/subdir dir3
</pre>

### Install on Windows (signed release)

Download `lldupdir-<version>-x64.zip` from the [release](https://github.com/landenlabs/lldupdir/releases),
unblock it, extract it, and run `powershell -ExecutionPolicy Bypass -File .\install-msix.ps1`.
`lldupdir.exe` and its MSIX package are signed with a self-signed `CN=LanDen Labs` certificate, which
the script trusts with one UAC prompt. The package puts the `lldupdir` command on your PATH.
`uninstall-msix.ps1` removes it again. See [how-to-install.md](how-to-install.md);
`scripts\build-dist.ps1` builds the signed zip locally.

### Install on macOS

Download `lldupdir-<version>-macos.pkg` from the [release](https://github.com/landenlabs/lldupdir/releases)
and open it; it installs a universal `lldupdir` in `/usr/local/bin`. A `.zip` with just the binary is
there too. See the macOS section of [how-to-install.md](how-to-install.md);
`scripts/build-dist-mac.sh` builds the pkg locally.

### License

```
Copyright 2026 Dennis Lang

Licensed under the Apache License, Version 2.0 (the "License");
you may not use this file except in compliance with the License.
You may obtain a copy of the License at

 http://www.apache.org/licenses/LICENSE-2.0
Unless required by applicable law or agreed to in writing, software
distributed under the License is distributed on an "AS IS" BASIS,
WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
See the License for the specific language governing permissions and
limitations under the License.
```
See [llcommon/LICENSE](llcommon/LICENSE) for the full license text.

Note: the bundled `xxhash64.hpp` retains its original Stephan Brumme copyright
notice per the acknowledgement above; it is not relicensed by this project's
Apache 2.0 license.

[Top](#top)
