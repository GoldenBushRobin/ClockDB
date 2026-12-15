FROM ubuntu:latest AS builder
RUN apt-get update
RUN apt-get install -y build-essential
RUN apt-get install -y cmake make

COPY . /app

WORKDIR /app/build
RUN cmake .. && make 

FROM ubuntu:latest
COPY --from=builder /usr/lib/x86_64-linux-gnu/libgomp.so.1 /usr/lib/x86_64-linux-gnu/libgomp.so.1

WORKDIR /app
COPY --from=builder /app/build/build /app/build
COPY --from=builder /app/build/search /app/search
