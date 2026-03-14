FROM ubuntu:jammy
ENV DEBIAN_FRONTED=noninteractive
RUN apt-get update && \
	apt-get install -y g++ make &&\
	rm -rf /var/lib/apt/lists/*
WORKDIR /app
COPY main01.cpp .
RUN g++ main01.cpp -o app
CMD ["./app"]  
