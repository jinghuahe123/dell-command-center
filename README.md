# dell-command-center

Unofficial Native C++ Qt app that wraps DELL's cctk driver for linux in a GUI. 

Based on the python version by DimseBoms.

**This software is distributed ‘as-is’ and without any warranty, whether express or implied, including but not limited to the implied warranties of merchantability, fitness for a particular purpose, and non‑infringement. The developers shall not be held liable for any claim, damages, or other liability arising from the use of this software.**

Features:

-  Terminal window embedded in application showing interactions with driver.
-  Lazy loading of driver values, loads GUI first then values preventing the illusion of a "stuck" state where nothing happens for a few seconds after launching the app.

Like the original, add an entry to sudoers to remove password requirement for every cctk command.
```
sudo visudo
```
```
# Dell CCTK
[YOUR_USERNAME_HERE_WITHOUT_BRACES] ALL = NOPASSWD: /opt/dell/dcc/cctk
```

