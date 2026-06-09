# This file is the library configuration for the ElodinSimBridge component type
# tests.
#
# In this file you can set the arguments used to build the component type under
# test, as well as those used to build any required modules which are built into
# the unit test. To do so, append to its C args meson variable. These variables
# are of the form 'component_types_example_Name_c_args' for the component type
# under test and 'modules_example_Name_c_args' for any required modules.
#
# Typically '-D' arguments are added to these variables to define preprocessor
# symbols which override those found in a component type's configuration header.
#
# You can also append to the `common_compile_args` variable here to set compiler
# arguments for the full build. These will apply globally to everything in the
# build, not just to the component type under test.
#
# This file will not be overwritten during code generation.

# Make sure we print everything in the unit test
component_types_ElodinSimBridge_c_args += '-DUTIL_LOG_LEVEL=4'
