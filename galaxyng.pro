TEMPLATE = subdirs
CONFIG += ordered
SUBDIRS = galaxynglib \
          galaxyngcmd
galaxyngcmd.depends = library
