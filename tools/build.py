import os

import assets

os.chdir(os.path.join(
    os.path.split(__file__)[0],
    "../build"
))

os.system("make")