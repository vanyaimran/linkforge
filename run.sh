#!/bin/sh
set -e
cd "$(dirname "$0")"
echo "Building LinkForge..."
g++ -std=c++17 -Wall -Wextra linkforge.cpp -pthread -o linkforge
exec python3 server.py
