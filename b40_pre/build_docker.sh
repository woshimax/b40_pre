#!/bin/bash
NAMESPACE="${1:-codebase_b40_app}"
docker build -t "$NAMESPACE" .