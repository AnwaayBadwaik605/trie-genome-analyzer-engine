#!/usr/bin/env bash

echo "Starting Genome C++ Server..."
cd backend
./genome_server.exe &
BACKEND_PID=$!

sleep 2

echo "Starting React Frontend..."
cd ../genome-ui
npm start &

FRONTEND_PID=$!

echo "Backend PID: $BACKEND_PID"
echo "Frontend PID: $FRONTEND_PID"

wait