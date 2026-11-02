cmake_minimum_required(VERSION 3.16)
project(CppFinanceProject)

set(CMAKE_CXX_STANDARD 17)

add_executable(CppFinanceProject test_main.cpp
        Option.h
        Option.cpp
        EuropeanVanillaOption.h
        EuropeanVanillaOption.cpp
        CallOption.h
        CallOption.cpp
        PutOption.h
        PutOption.cpp
        BlackScholesPricer.h
        BlackScholesPricer.cpp
        MT.h
        MT.cpp
        AsianOption.h
        AsianOption.cpp
        AsianCallOption.h
        AsianCallOption.cpp
        AsianPutOption.h
        AsianPutOption.cpp
        BlackScholesMCPricer.h
        BlackScholesMCPricer.cpp)