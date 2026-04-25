FROM epitechcontent/epitest-docker

COPY . .

RUN make re

ENTRYPOINT [ "./raytracer", "julian.cfg" ]