This page describes how to install the latest Heroes Car package. It assumes you have [downloaded the latest release](Downloading.md).

Windows
-------

-   Double click the **heroes-car-*yyyy-mm-dd*.exe** file (probably in your **Downloads** folder).
-   Follow the instructions in the wizard that opens.
-   Start Heroes Car from the Start menu (if you have chosen to install the shortcuts).

OS X
----

-   If your browser hasn't automatically opened it, double click the **heroes-car-mac-*yyyy-mm-dd*.dmg** file (probably in your **Downloads** folder).
-   Drag or copy the **Heroes Car** application from the resulting mounted disk image named **Heroes Car** to your **Applications** folder.
-   Double-click the **Heroes Car** application now found in your **Applications** folder.

Linux
-----

Heroes Car hasn't been released with a standalone binary package for several releases. If you think you could help us with this, please post in the forums!

FreeBSD
-------

To install the binary package, just use **pkg\_add**:

    pkg_add -r heroes-car
    cd /usr/ports/games/heroes-car-data && make install clean clean-depends

<Category:Installation>
