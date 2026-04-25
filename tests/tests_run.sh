#!/bin/bash

##  Colors
GRN='\033[0;32m'
RED='\033[0;31m'
YEL='\033[1;33m'
NC='\033[0m' # No Color

CXXFLAGS='-Wall -Wextra -g'

TOTAL=0
GOOD='🥵'
SUCCESS=0
GOOD_LOG="tests/.leru.log"
echo -n "" > ${GOOD_LOG}
BAD='💀'
FAILURE=0
BAD_LOG="tests/.match.log"
echo -n "" > ${BAD_LOG}


#   $1  TEST NAME
#   $2  TEST_SOURCE
#   $3  CODE_SOURCE
#   $4  FLAGS
function tests_run() {
    BIN=".$1_t.out"
    RELEVANT_LOG="-"
    RELEVANT_COLOR="-"
    
    echo -e "${YEL} Testing $1... ${NC}"
    g++ $3 $2 ${CXXFLAGS} -o ${BIN} $4
    valgrind -s ./${BIN}
    if [ $? -eq 0 ]
    then
        RELEVANT_LOG=${GOOD_LOG}
        RELEVANT_COLOR=${GRN}
        SUCCESS=$((1 + $SUCCESS))
    else
        RELEVANT_LOG=${BAD_LOG}
        RELEVANT_COLOR=${RED}
        FAILURE=$((1 + $FAILURE))
    fi
    echo -e "${RELEVANT_COLOR}   -$1${NC}" >> ${RELEVANT_LOG}
    TOTAL=$((1 + $TOTAL))
    rm ${BIN} || true
}
#RESULTS
function print_result() {
    echo -e "${YEL}\nResults:${NC}"

    #Success
    if (( ${SUCCESS} > 0 ))
    then
        echo -e "${GRN}[${GOOD}]Success:\t${SUCCESS}/${TOTAL}"
        cat ${GOOD_LOG}
        echo -ne "${NC}"
    fi

    #Failure
    if (( ${FAILURE} > 0 ))
    then
        echo -e "\n${RED}[${BAD}]Failure:\t${FAILURE}/${TOTAL}"
        cat ${BAD_LOG}
        echo -n -e "${NC}"
    fi
    echo -e "${NC}"
    rm ${BAD_LOG} || true
    rm ${GOOD_LOG} || true
    return
}

tests_run "Image" "tests/image_t.cpp" "src/vector3/vector3.cpp src/utilities/random/random.cpp src/image/image.cpp"
tests_run "Factory" "tests/Factory_t.cpp" "src/vector3/vector3.cpp src/utilities/random/random.cpp src/utilities/interval/interval.cpp src/ray/ray.cpp \
                     src/object/transform.cpp src/object/hitrecord.cpp src/object/AObject.cpp src/object/sphere/sphere.cpp \
                     src/material/AMaterial.cpp src/material/metal/metal.cpp"
tests_run "sfWindow" "tests/windowPlugin_t.cpp plugin_src/window/sfWindow/sfWindow.cpp plugin_src/APlugin.cpp" "-lsfml-graphics	-lsfml-window -lsfml-system"
print_result