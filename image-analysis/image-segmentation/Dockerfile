
FROM python:3.13-slim

LABEL MAINTAINER="John Naylor <jonaylor89@gmail.com>"

# Install uv
COPY --from=ghcr.io/astral-sh/uv:latest /uv /bin/uv

# cd to /app
WORKDIR /app

# Copy uv configuration files
COPY pyproject.toml uv.lock ./

# Install dependencies
RUN uv sync --frozen --no-cache

# copy source code to /app
COPY . /app/

# run script
CMD ["uv", "run", "python", "/app/main.py"]
