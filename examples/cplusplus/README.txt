Please make sure that you downloaded and installed proper OneTick build.

Build should match desired compiler and bitness of your computer.
You can find build info in file <install_dir>/one_market_data/one_tick/setup/build.txt 

Please use portable examples if version of compiler used in OneTick build and installed on your computer are mismatched. 

For Windows:
    You can compile and build our examples on Windows by using tools that are included in Visual Studio.
    The Microsoft C++ (MSVC) compiler toolset is also downloadable as a standalone package. You don't need to install the Visual Studio IDE if you don't plan to use it.
    
    For more info see 
    https://learn.microsoft.com/en-us/cpp/build/building-on-the-command-line?view=msvc-160
    
    To build examples please run command nmake -f Makefile.nt.

For UNIX:
    To build examples in this directory using g++ compiler,
    run command make -f Makefile.unix. 


Building the examples will result in creation of all examples listed in target TARG of correspondig makefile.  
You can run each of these executables without any parameters to display their usage.

ud_classes_generated.cpp was generated from custom class description file ud_class_descriptions.txt using script generate_udf.pl.
To regenerate it, run command make -f Makefile.unix generate_src on UNIX or make -f Makefile.nt generate_src on Windows.
