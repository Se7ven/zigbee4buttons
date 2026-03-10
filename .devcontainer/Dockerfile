ARG DOCKER_TAG=release-v5.5
FROM espressif/idf:${DOCKER_TAG}

ENV LC_ALL=C.UTF-8
ENV LANG=C.UTF-8

# remove official ESP-IDF
#RUN rm -rf /opt/esp/idf

# Clone forked ESP-IDF repository
#RUN git clone --recursive -b ble-mesh-fixes https://github.com/ludodefgh/esp-idf.git /opt/esp/idf
#RUN git clone --recursive -b v5.5 https://github.com/espressif/esp-idf.git /opt/esp/idf

# Install ESP-IDF tools (compilers, debuggers, etc.)
#RUN /opt/esp/python_env/idf5.5_py3.12_env/bin/python /opt/esp/idf/tools/idf_tools.py install

RUN apt-get update -y && apt-get install udev nodejs npm git pip -y
RUN /opt/esp/idf/install.sh
RUN /usr/bin/python -m pip install -r /opt/esp/idf/tools/requirements/requirements.core.txt --break-system-packages
RUN echo "source /opt/esp/idf/export.sh > /dev/null 2>&1" >> ~/.bashrc

ARG ESP_IDF_VERSION=5.5
ARG IDF_PYTHON_CHECK_CONSTRAINTS=no
ARG IDF_TOOLS_EXPORT_CMD=/opt/esp/idf/export.sh
ARG IDF_TOOLS_INSTALL_CMD=/opt/esp/idf/install.sh
ARG IDF_TOOLS_PATH=/opt/esp
ENV IDF_PYTHON_ENV_PATH=/opt/esp/python_env/idf5.5_py3.12_env
ENV ESP_ROM_ELF_DIR=/opt/esp/tools/esp-rom-elfs/20241011/
ENV PATH="$PATH:/opt/esp/tools/riscv32-esp-elf/esp-14.2.0_20251107/riscv32-esp-elf/bin:/opt/esp/tools/xtensa-esp-elf/esp-14.2.0_20251107/xtensa-esp-elf/bin"
ENTRYPOINT [ "/opt/esp/entrypoint.sh" ]

CMD ["/bin/bash", "-c"]