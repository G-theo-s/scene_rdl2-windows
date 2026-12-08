// Copyright 2026 theo-s | Gramoria
// SPDX-License-Identifier: Apache-2.0

// Windows only (see CMakeLists.txt): the definition the LibLaden test DSOs import. Its DLL is built
// where no DSO search looks, so loading a LibLaden DSO fails, as it does on Linux.

#include "ImaginaryLib.h"

void
ImaginaryThing::doTheThing()
{
}
