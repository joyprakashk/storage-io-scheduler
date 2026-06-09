#!/bin/bash
# Enterprise Deployment Script for Linux
# Packages application with Qt6 runtime dependencies

set -e

echo "========================================"
echo "Storage I/O Scheduler - Linux Deployment"
echo "========================================"
echo

# Check if build exists
if [ ! -f "build/gui/storage-scheduler-gui" ]; then
    echo "ERROR: GUI executable not found. Run cmake build first."
    exit 1
fi

# Create deployment directory
DEPLOY_DIR="deploy/linux"
rm -rf "$DEPLOY_DIR"
mkdir -p "$DEPLOY_DIR"

echo "[1/5] Copying executables..."
cp build/cli/storage-scheduler "$DEPLOY_DIR/"
cp build/gui/storage-scheduler-gui "$DEPLOY_DIR/"
chmod +x "$DEPLOY_DIR/storage-scheduler"
chmod +x "$DEPLOY_DIR/storage-scheduler-gui"

echo "[2/5] Detecting Qt6 dependencies..."
# Use ldd to find Qt libraries
QT_LIBS=$(ldd build/gui/storage-scheduler-gui | grep Qt6 | awk '{print $3}')

if [ -z "$QT_LIBS" ]; then
    echo "WARNING: No Qt6 libraries detected. They may be statically linked."
else
    echo "[3/5] Copying Qt6 libraries..."
    mkdir -p "$DEPLOY_DIR/lib"
    for lib in $QT_LIBS; do
        cp "$lib" "$DEPLOY_DIR/lib/"
    done
    
    # Create launcher script with LD_LIBRARY_PATH
    cat > "$DEPLOY_DIR/storage-scheduler-gui.sh" << 'EOF'
#!/bin/bash
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
export LD_LIBRARY_PATH="$SCRIPT_DIR/lib:$LD_LIBRARY_PATH"
exec "$SCRIPT_DIR/storage-scheduler-gui" "$@"
EOF
    chmod +x "$DEPLOY_DIR/storage-scheduler-gui.sh"
fi

echo "[4/5] Copying documentation..."
mkdir -p "$DEPLOY_DIR/docs"
cp README.md LICENSE "$DEPLOY_DIR/"
cp docs/*.md "$DEPLOY_DIR/docs/"

echo "[5/5] Creating desktop entry..."
cat > "$DEPLOY_DIR/storage-scheduler.desktop" << EOF
[Desktop Entry]
Type=Application
Name=Storage I/O Scheduler
Comment=Disk scheduling simulator and benchmarking tool
Exec=$(pwd)/$DEPLOY_DIR/storage-scheduler-gui.sh
Terminal=false
Categories=Development;System;
EOF

# Create VERSION file
cat > "$DEPLOY_DIR/VERSION.txt" << EOF
Product: Storage I/O Scheduler
Version: 1.0.0
Architecture: $(uname -m)
Build Date: $(date)

Contents:
- storage-scheduler (CLI)
- storage-scheduler-gui (GUI)
- Qt6 runtime libraries
- Documentation
EOF

echo
echo "========================================"
echo "Deployment Complete!"
echo "========================================"
echo
echo "Package location: $DEPLOY_DIR"
echo
ls -lh "$DEPLOY_DIR"
echo
echo "To create tarball:"
echo "  tar -czf storage-scheduler-linux-$(uname -m).tar.gz -C deploy linux"
echo
echo "To create AppImage:"
echo "  Install linuxdeployqt: https://github.com/probonopd/linuxdeployqt"
echo "  linuxdeployqt $DEPLOY_DIR/storage-scheduler-gui -bundle-non-qt-libs -appimage"
echo
echo "To install system-wide:"
echo "  sudo cp $DEPLOY_DIR/storage-scheduler /usr/local/bin/"
echo "  sudo cp $DEPLOY_DIR/storage-scheduler-gui /usr/local/bin/"
echo "  sudo cp $DEPLOY_DIR/storage-scheduler.desktop /usr/share/applications/"
echo
