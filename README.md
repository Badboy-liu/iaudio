报错
1.cmake报错COMPONENT 
```c++
CMake Error in CMakeLists.txt:
  Imported target "SoundTouch::SoundTouch" includes non-existent path

    "E:/vcpkg/installed/x64-windows/COMPONENT"

  in its INTERFACE_INCLUDE_DIRECTORIES.  Possible reasons include:

  * The path was deleted, renamed, or moved to another location.

  * An install or uninstall procedure did not complete successfully.

  * The installation package was faulty and references files it does not
  provide.
```

```c++
解决思路是   
需要去删除 SoundTouchTargets.cmake 里面的  ${_IMPORT_PREFIX}/COMPONENT;${_IMPORT_PREFIX}/SoundTouch
set_target_properties(SoundTouch::SoundTouch PROPERTIES
  #INTERFACE_INCLUDE_DIRECTORIES "${_IMPORT_PREFIX}/include;${_IMPORT_PREFIX}/include;${_IMPORT_PREFIX}/COMPONENT;${_IMPORT_PREFIX}/SoundTouch"
  INTERFACE_INCLUDE_DIRECTORIES "${_IMPORT_PREFIX}/include;${_IMPORT_PREFIX}/include;"

)
```
