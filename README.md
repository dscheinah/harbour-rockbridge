# RockBridge

System utility to forward notifications from Sailfish OS native to Android AppSupport using the Intent API of Gadgetbridge.

It registeres an elevated setuid background daemon to communicate via `appsupport-attach am broadcast`.

Handling notifications and calls is done with the help of a submodule pointing to https://github.com/piggz/libwatchfish.
