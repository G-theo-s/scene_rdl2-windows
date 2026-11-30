# Copyright 2023-2024 DreamWorks Animation LLC
# SPDX-License-Identifier: Apache-2.0

# ----------------------------------------------------------------------

import os as _os
if _os.name == "nt":
    # Since Python 3.8, Windows extension modules do not find their DLLs through PATH: add the release's
    # bin\ (<release>\python\lib\pythonX.Y\scene_rdl2\ -> <release>\bin) and the PATH entries that exist.
    _bin = _os.path.normpath(_os.path.join(_os.path.dirname(__file__), "..", "..", "..", "..", "bin"))
    for _d in [_bin] + _os.environ.get("PATH", "").split(_os.pathsep):
        if _d and _os.path.isdir(_d):
            try:
                _os.add_dll_directory(_d)
            except OSError:
                pass
    # scene_rdl2 guesses the DSO folder from the executable, which for a Python interpreter is not the
    # release: default to the release's rdl2dso\, as the bin\*.cmd launchers do
    _dso = _os.path.normpath(_os.path.join(_bin, "..", "rdl2dso"))
    if "RDL2_DSO_PATH" not in _os.environ and _os.path.isdir(_dso):
        _os.environ["RDL2_DSO_PATH"] = _dso

from .__scene_rdl2__ import *

# ----------------------------------------------------------------------

