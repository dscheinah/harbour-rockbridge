TEMPLATE = subdirs

SUBDIRS += \
    harbour-rockbridge \
    harbour-rockbridge-attach \
    harbour-rockbridged

DISTFILES += \
    rpm/harbour-rockbridge.spec \
    LICENSE

OTHER_FILES += \
    .gitignore \
    .gitmodules \
    README.md
