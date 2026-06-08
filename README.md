# Cache-&-Logs-2-Trash

## Introduction

A quick simple `C++` project I made to make it easier to delete `caches`, `logs`, and other selected files on **`macOS`**, without needing to download heavy apps like `CCleaner` or `CleanMyMac`.

---

## Warning

This project **will not be recieving updates** as I made it real quick to save time. This also has **only been tested on the `2017 MacBook Air`, software version `12.7.6`**, however it theoretically should work on any `macOS` version.

### USE AT YOUR OWN RISK

---

## How to Use

* **Download** the `.zip` "`Cache-And-Logs-2-Trash.zip`" in `releases`
* **Extract** the `.zip` "`Cache-And-Logs-2-Trash.zip`"
* **Run** the executable binary "``Cache-&-Logs-2-Trash``"
* **Input**
    * 1 to clear Caches
    * 2 to clear Logs
    * 0 to close
* **Empty** Trash ("`/.Trash`") if you want :>!

---

## FAQ

### What does Cache-&-Logs-2-Trash do?

This moves files from:

* "`~/Library/Caches`"
* "`~/Library/Logs`"

into the Trash folder ("`~/.Trash`").

---

### Does this permanently delete files?

Nope

All files are moved to Trash ("`~/.Trash`"), so you should be able to restore them manually if needed.

To permanently remove them, empty the Trash ("`~/.Trash`") yourself.

---

### Is this safe to use?

It should be!

Most files inside "`~/Library/Caches`" and "`~/Library/Logs`" are temporary files created by applications or `macOS` itself

However, clearing them could lead to:

* slower first launches
* apps rebuilding caches
* some very temporary preferences/history resetting

---

### Why do some files "Fail to move"?

Some files are still actively being used by:

* macOS background services
* open applications
* protected system processes

Those files cannot be moved while they are in use.

This is normal, to fix close those apps or restart your `Mac`, but still some files won't move.

---

### Why do cache folders stay or come back after clearing them?

This doesn't delete the folders, it deletes the contents of them. Along with this many applications automatically recreate cache folders after being launched again.

---

### Why are some folders emptied while others remain?

This trys to move all accessible files and folders.

If a file or folder is protected, locked, or currently in use, it will probably stay in place.

---

### Does this require administrator permissions?

Usually No.

This only accesses files inside your own home directory:

* "`~/Library/Caches`"
* "`~/Library/Logs`"
* "`~/.Trash`"

Because of this, admin (`sudo`) perms aren't usually needed.

---

### Can this damage my `Mac`?

It shouldn't, as this is intended only for clearing temporary cache and log files.

But, it was made pretty quickly hasn't been testing too many more devices.

Works fine on mine but use at your own risk.

---

### What Macs has this been tested on?

Currently only tested on:

    * my
    * `MacBook Air 2017`
    * macOS `12.7.6`

But it should theoretically work on other `macOS` versions as well.

---

### Why not just use `CleanMyMac` or `CCleaner`?

Because this is

* a lightweight alternative
* a small personal C++ project
* a way to avoid installing large cleanup applications

But may still be usefull if you would like a `GUI` or other features I didn't feel like implementing.

---

### Why are the terminal colors weird or missing?

This uses `ANSI` escape color codes.

Colors should work properly in:

* `macOS` `Terminal`
* `VS Code` `Terminal`
    * May be modified by your theme tho (mine was).
* most modern `Terminal`s

Some `Terminal`s may not fully support ANSI coloring.

---

### Why does the program move files instead of deleting them?

I feel like moving files to Trash is safer as it kinda has a safety net as:

* mistakes can be undone
* files can be restored
* accidental deletions are less dangerous

---

### Does this clear browser passwords or saved accounts?

Nope.

This program only moves `cache`s and `log`s.

It can't remove:

* saved passwords
* browser accounts
* keychain data
* personal documents

unless those are in "`~/Library/Caches`" or "`~/Library/Logs`" for some reason, which which they are most likely not in use anyway.

---

### Why are there still files left after running it?

Some files may:

* be protected by macOS
* still be open
* immediately regenerate themselves
* require the owning application to be closed first

Closing apps or restarting before running could help.

---

### Will this ever come to `Windows`?

Not until I get a `Windows` or I have the time.
