FROM alpine AS temp-alpine-layer
WORKDIR /home

RUN apk update && apk add curl
RUN curl -LO ftps://user:pass@ftp.onetick.com/dist/one_market_data_server_64_gcc4.8_Linux_x86_64.tar.gz
RUN tar -xf /home/one_market_data_server_64_gcc4.8_Linux_x86_64.tar.gz

FROM centos
WORKDIR /home/omd
COPY --from=temp-alpine-layer /home/one_market_data one_market_data

ENV OMD_ROOT=/home/omd
ENV PATH=${PATH}:${OMD_ROOT}/one_market_data/one_tick/bin/
ENV LD_LIBRARY_PATH=${LD_LIBRARY_PATH}:${OMD_ROOT}/one_market_data/one_tick/bin/:${OMD_ROOT}/one_market_data/one_tick/lib/
ENV ONE_TICK_CONFIG=${OMD_ROOT}/client_data/config/one_tick_config.txt

EXPOSE 40001
ENTRYPOINT  [ "/bin/bash","-c","local_license_getter.exe -features COLL,LOAD,QUERY && tick_server.exe -port 40001"]