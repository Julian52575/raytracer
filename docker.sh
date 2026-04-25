#!/bin/bash

make fclean

sudo docker build . -t raytracer

sudo docker container run raytracer