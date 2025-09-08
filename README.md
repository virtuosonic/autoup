# autoup
Minimalist software updater, using Qt6 to download and run an installer

## config.json
This file lives on the user’s machine (e.g. in C:\MyApp\config.json).
It tells the updater what version is installed and where to fetch update info.
``` json
{
  "version": "1.0.0",             // (string) current installed version of the app
  "updateUrl": "https://example.com/update.json"  // (string) URL pointing to the update manifest
}
```
## update.json
This file is published online.
It tells the updater what the latest version is and where to download the installer.
``` json
{
  "version": "1.2.0",                                     // (string) latest available version
  "installer": "https://example.com/downloads/setup.exe"  // (string) direct download link to NSIS installer
  // optional fields you may add later:
  // "sha256": "abcdef1234..."    // checksum for integrity validation
  // "releaseNotes": "https://example.com/release-notes"  // link to changelog
}
```

## TODO
- tests
- cli option (QCommandLineParser)
- modes
    - one shot
	- background 
	- print temp install file
	
