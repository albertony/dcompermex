# DComPermEx

Command-line utility for setting launch, activate and access permissions for COM servers,
as well as the identity it should run as. Normally these tasks must be done manually
using Windows' built-in "DCOM Config" utility, part of the "Component Services" management console,
accessible from the "Administrative Tools" Control Panel, `dcomcnfg.exe`, or `mmc.exe C:\WINDOWS\system32\comexp.msc`.
You can dive into WMI, PowerShell etc for changing the configuration from command line,
but often a good old command line application is the easiest and best solution.

DComPermEx is an extended version of Microsoft's DCOM permission command line utility DComPerm,
published only as source code - a sample that demonstrates the API used in Windows
classic desktop applications. Originally published in Windows 7 SDK, but also
available on Microsoft's GitHub account: <https://github.com/Microsoft/Windows-classic-samples/tree/master/Samples/Win7Samples/com/fundamentals/dcom/dcomperm>.

Microsoft has never published the utility in any other form than source code,
but I do build and release it from my separate branch containing the original
untouched source code (but with my own build configuration). If you for some
reason don't want my latest version with [additional features](#extended-features)
you can use my builds of the [original version](#release-10).

The application is a stand-alone single-binary, and I build it with the Visual C++
runtime libraries statically linked in - which makes it easy to copy around where
you need it, and also easy to use in an installer custom action.

## Extended features

My extended version is released as `DComPermEx.exe` with version 2.0 and higher.
The highlights of extended features are described below. See [changelog](#changelog)
for details.

### List permissions as XML

All list operations support an additional argument "xml" which will return the permission
list XML formatted, for easier processing in PowerShell scripts etc.

### Setting application permissions to none

The original version supports setting application level permissions to machine default,
or customizing it by adding or removing permissions for a specified principal. When you
customize the permissions for an application for the first time it will be initialized
to some proper defaults before the customization is applied (from code comment: "Sets
the default ACEs in a ACL for the enhanced COM security model."). Note that these defaults
are not necessarily the same as the machine defaults, which is what will be set when you
do the same from the "DCOM Config" part of the "Component Services" user interface.

If you for instance want to set permissions only for a single principal you have to
remove all others from the default set. To simplify this I introduced a new option to set
permissions to "none", which clears the ACL - effectively setting deny for everyone.
Due to risk of getting yourself into problems, this option is only possible on a specific
AppID, and even then; please use with care!

## Usage

The main purpose of this utility is to be able to script setting of DCOM permissions.
But I also found it very useful when I unintentionally removed the special group "SELF"
from the machine level access permissions in DCOM Config. I could not find any way
to add that special group back into the permission list using the DCOM Config user
interface. DComPerm(Ex) to the rescue:

`DComPermEx.exe -da set "NT AUTHORITY\SELF" permit level:l,r`

See the complete syntax description as reported by the command line utility itself, below.

**Note:** Many of the operations need the application to be run as administrator (elevated) to work properly!

```text
Syntax: DComPermEx.exe <option> [...]

Options:
   -ma <"set" or "remove"> <Principal Name> ["permit" or "deny"] ["level:l,r"]
   -ma list [xml]
       Modify or list the machine access permission list

   -ml <"set" or "remove"> <Principal Name> ["permit" or "deny"] ["level:l,r,ll,la,rl,ra"]
   -ml list [xml]
       Modify or list the machine launch permission list

   -da <"set" or "remove"> <Principal Name> ["permit" or "deny"] ["level:l,r"]
   -da list [xml]
       Modify or list the default access permission list

   -dl <"set" or "remove"> <Principal Name> ["permit" or "deny"] ["level:l,r,ll,la,rl,ra"]
   -dl list [xml]
       Modify or list the default launch permission list

   -aa <AppID> <"set" or "remove"> <Principal Name> ["permit" or "deny"] ["level:l,r"]
   -aa <AppID> default
   -aa <AppID> none
   -aa <AppID> list [xml]
       Modify or list the access permission list for a specific AppID

   -al <AppID> <"set" or "remove"> <Principal Name> ["permit" or "deny"] ["level:l,r,ll,la,rl,ra"]
   -al <AppID> default
   -al <AppID> none
   -al <AppID> list [xml]
       Modify or list the launch permission list for a specific AppID

   -runas <AppID>
   -runas <AppID> <Principal Name> <Password>
   -runas <AppID> "Interactive User"
   -runas <AppID> "Launching User"
       Get or set the RunAs information for a specific AppID

   -help
   -version
       Show this help and the application version

level:
   ll - local launch (only applies to {ml, dl, al} options)  
   rl - remote launch (only applies to {ml, dl, al} options)  
   la - local activate (only applies to {ml, dl, al} options)  
   ra - remote activate (only applies to {ml, dl, al} options)  
   l  - local (local access - means launch and activate when used with {ml, dl, al} options)  
   r  - remote (remote access - means launch and activate when used with {ml, dl, al} options)  

Examples:
   dcompermex -da set redmond\t-miken permit level:r
   dcompermex -dl set redmond\jdoe deny level:rl,ra
   dcompermex -aa {12345678-1234-1234-1234-00aa00bbf7c7} list
   dcompermex -al {12345678-1234-1234-1234-00aa00bbf7c7} remove redmond\t-miken
   dcompermex -runas {12345678-1234-1234-1234-00aa00bbf7c7} redmond\jdoe password
```

## System requirements

The current build configuration means Windows 10 and Windows Server 2016 (or newer) are supported.
This is the minimum for applications built with Visual Studio 2026 (MSVC Build Tools 14.50).
If you need to run on older versions of Windows, use release 2.0.3 or older.

## Changelog

### Release 2.0.4

* Fix issue where the runas password was stored, retrieved and removed under the wrong name when the AppID was specified without curly braces.
* Fix issue where anonymous users lost their default local access when machine access permissions were set for the first time.
* Fix issue where setting application permissions to none crashed instead of reporting an error, for example when not run as administrator.
* Fix issue where listing permissions could show the default permissions followed by an error, or show the default permissions when they could not be read.
* Fix issue where changing permissions crashed if they were stored without an owner or group, for example by a script using an SDDL string.
* Errors and wrong usage now give a non-zero exit code (the Windows error code for errors), so scripts and installers can detect failures.
* Removed the keypress prompt in the usage help, which could make unattended runs with wrong arguments hang.
* Extra arguments to set are now reported as wrong usage, instead of making it ignore the level and set all rights.
* Migrated build configuration to Visual Studio 2026 / MSVC Build Tools 14.50.
* Raised minimum supported Windows version to Windows 10 / Server 2016 (previously Vista / Server 2008), as required by the new build tools.
* Minor improvement in usage help text.

### Release 2.0.3

* Automatically remove stored runas password when setting Interactive or Launching user.
* Add support for retrieving runas information.
* Minor improvement in usage help text.

### Release 2.0.2

* Fix issue where wrong user account information could be shown, as a result of LookupAccountSid call failing.
* Migrated build configuration to Visual Studio 2022 / Visual C++ 14.30.
* Changed build configuration from Multi-Byte Character Set to Unicode Character Set.
* Added 64-bit build configuration.
* Output text according to system locale.

### Release 2.0.1

* Migrated build configuration to Visual Studio 2017, and set more explicit minimum
system requirements in build configuration (but minimum is the same
Windows Vista / Server 2008 as in previous version).

### Release 2.0

**Note:** Major version 2 and higher releases contain extended features, built as binary `DComPermEx.exe`.

* Added option to set application permissions to none, which clears the ACL effectively setting deny for everyone.
Due to risk of getting yourself into problems, this option is only possible on specific AppID, and
even then use with care!
* Added list option to return permission lists in XML format.

### Release 1.0

**Note:** Major version 1 releases contain the original source code from Microsoft only,
built as binary `DComPerm.exe`.

* Migrated build configuration to Visual Studio 2015 Update 3.
* Statically linking the Visual C++ run-time library to avoid any dependencies.
* Setting version and other resource info.
* Started with a copy of the original source code from [Microsoft's Windows-classic-samples](https://github.com/Microsoft/Windows-classic-samples/tree/master/Samples/Win7Samples/com/fundamentals/dcom/dcomperm).

## Contributing

See the original [readme.htm](http://htmlpreview.github.io/?https://github.com/albertony/dcompermex/blob/master/readme.htm)
for basic introduction to the source code.

## License

Licensed under the [MIT License](LICENSE), like the Microsoft sample it is based on.
