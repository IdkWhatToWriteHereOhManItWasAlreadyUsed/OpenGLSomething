#!/bin/bash

# Принудительно используем только NVIDIA дискретную карту
export __NV_PRIME_RENDER_OFFLOAD=1
export __GLX_VENDOR_LIBRARY_NAME=nvidia
export __GL_ASYNC_ALLOW_PAGEFAULT=1

# Явно отключаем AMD встроенную
export DRI_PRIME=1  # 1 = дискретная (NVIDIA)
export AMD_DEBUG=nodcc  # Отключаем некоторые оптимизации AMD если они мешают

# Отключаем возможное использование Mesa/AMD
export MESA_LOADER_DRIVER_OVERRIDE=
unset MESA_GL_VERSION_OVERRIDE
unset MESA_GLSL_VERSION_OVERRIDE

# Для Vulkan
export __VK_LAYER_NV_optimus=NVIDIA_only
export VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/nvidia_icd.json

cd "$(dirname "$0")"

echo "=== GPU Configuration ==="
echo "Using: NVIDIA Discrete GPU only"
echo "Disabled: AMD Integrated Graphics"
echo ""

# Проверка NVIDIA
if ! command -v nvidia-smi &> /dev/null; then
    echo "WARNING: nvidia-smi not found. NVIDIA drivers may not be installed."
    echo "Check: lsmod | grep nvidia"
fi

# Запуск
echo "Starting application..."
./build/OpenGLSomething "$@"
