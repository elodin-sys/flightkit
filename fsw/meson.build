###########################
# Workspace Project Setup #
###########################

project(
    'elodin',
    ['c'],
    # Set project options. These should not be changed.
    default_options : [
        'c_std=gnu99',
        'default_library=static',
        'b_staticpic=false',
    ],
    meson_version: '>=0.53',
)

# We always do cross builds
assert(meson.is_cross_build())

###############################
# Build Options and Variables #
###############################

# This meson.build file builds a single executable. It supports the building of
# an executable which is *either* a Flightkit deployment, or a component type's
# unit test.
#
# To achieve this, both sets of sources are structured in very similar ways.
# The differences between deployments and unit tests are captured by the
# differences in the following options.
#
# exec_source_path is the relative path from the workspace root to the
# user-maintained source code for the executable to be built. For deployments
# in this workspace hfk sets this to the path to the deployment initialisation
# data:
#
#   missions/<mission>/<target>/<deployment>
#
# For unit tests in this workspace, hfk sets this to the path to the test
# directory:
#
#   library/component_types/<component type>/test
#
exec_source_path = get_option('exec_source_path')

# generated_exec_source_path is the relative path from the workspace root to the
# generated source code for the executable to be built. This directory must
# also contain the meson.build which lists the dependency subdirectories.
#
# Typically hfk sets generated_exec_source_path to exec_source_path prefixed
# with 'generated'. If the artefact being generated is within a required bundle
# then the bundle name and version appear between 'generated' and
# exec_source_path.
generated_exec_source_path  = get_option('generated_exec_source_path')

# exec_install_path is the absolute path to which the built binary will be
# installed by meson once the build is complete. For deployments in this
# workspace hfk sets this to:
#
#   /.../output/missions/<mission>/<target>/<deployment>
#
# For unit tests in this workspace hfk sets this to:
#
#   /.../output/library/component_types/<component type>/<build config>
exec_install_path = get_option('exec_install_path')

# The directory used to store Flightkit internal artefacts. Concretely this
# means gen-one-c and unpacked required bundles. The existence and layout of
# artefacts within 'hfk_internals' should *not* be assumed to be stable.
hfk_internals = '.hfk'

#######################
# Locate dependencies #
#######################

# Get various dependency paths from the generated tree. These paths are
# generated from the mission model by the Flightkit tooling.
#
# The meson.build in this subdirectory must define the following variables:
#
# Variable          | Type            | Description
# ==================+=================+========================================
# board_dir         | str             | The directory this executable's board
#                   |                 | is found in.
# ------------------+-----------------+----------------------------------------
# board             | str             | The name of the board to build this
#                   |                 | executable for.
# ------------------+-----------------+----------------------------------------
# osal_dir          | str             | The directory this executable's OSAL is
#                   |                 | found in.
# ------------------+-----------------+----------------------------------------
# osal              | str             | The name of the OSAL to build this
#                   |                 | executable for.
# ------------------+-----------------+----------------------------------------
# artefact_subdirs  | list[str]       | The ordered list of subdirectories to
#                   |                 | visit such that this executable can be
#                   |                 | built. Each directory is either in the
#                   |                 | library/ tree (or a bundle's
#                   |                 | library/ tree) or the generated/ tree
#                   |                 | (or a bundle's generated/ tree).
# ------------------+-----------------+----------------------------------------
# *_c_args          | list[str]       | Lists of compile time arguments for
#                   |                 | OSALs, boards, components, modules and
#                   |                 | services. These are declared early here
#                   |                 | in the dependency file so that they can
#                   |                 | be appended to later in the library
#                   |                 | lib_config directory. These will also
#                   |                 | have `common_compile_args` added to them
#                   |                 | later as well.
subdir(generated_exec_source_path / 'dependencies')

##########################
# Source library config  #
##########################

subdir(exec_source_path / 'lib_config')

#########
# Build #
#########

# Build gen-one-c, the required OSAL and the required board
arch_includes = include_directories(
    board_dir / board / 'include',
    osal_dir / osal / 'include',
    # Pull in board-specific headers in the OSAL
    osal_dir / osal / board / 'include'
)
# Note that gen-one-c also defines default compiler options
subdir(hfk_internals / 'gen-one-c')
subdir(osal_dir / osal)
subdir(board_dir / board)

# Now visit the required subdirs generated from the model. Each corresponds to
# either the library/ or generated/ part of a GenOne:C model artefact.
foreach artefact_subdir: artefact_subdirs
    subdir(artefact_subdir)
endforeach

# Finally, visit the executable's paths. We visit the user-maintained
# subdirectory first, followed by the tooling-maintained subdirectory which
# ultimately makes the executable() call.
subdir(exec_source_path)
subdir(generated_exec_source_path)
