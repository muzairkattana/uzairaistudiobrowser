# 🏗️ UZAIRAISTUDIO Browser - Build Instructions

## Prerequisites (Install on Linux/WSL2)

### Ubuntu/Debian:
```bash
sudo apt update
sudo apt install -y \
    meson ninja-build \
    libwebkitgtk-6.0-dev \
    libadwaita-1-dev \
    libglib2.0-dev \
    libgtk-4-dev \
    libgcr-4-dev \
    libsoup-3.0-dev \
    libarchive-dev \
    libgstreamer1.0-dev \
    libgstreamer-plugins-base1.0-dev \
    libportal-gtk4-dev \
    appstream-util \
    desktop-file-utils \
    gettext \
    blueprint-compiler
```

### Fedora/RHEL:
```bash
sudo dnf install -y \
    meson ninja-build \
    webkitgtk6.0-devel \
    libadwaita-devel \
    glib2-devel \
    gtk4-devel \
    gcr-devel \
    libsoup3-devel \
    libarchive-devel \
    gstreamer1-devel \
    gstreamer1-plugins-base-devel \
    libportal-gtk4-devel \
    appstream-devel \
    desktop-file-utils \
    gettext \
    blueprint-compiler
```

## 🚀 Build Steps

1. **Navigate to project directory:**
```bash
cd UZAIRAISTUDIO
```

2. **Create build directory:**
```bash
meson setup builddir
```

3. **Compile the browser:**
```bash
ninja -C builddir
```

4. **Install (optional):**
```bash
sudo ninja -C builddir install
```

## 🔍 Testing the Browser

### Method 1: Run from build directory
```bash
# Run the compiled executable directly
./builddir/src/uzairaistudio
```

### Method 2: Run with debug info
```bash
# Run with verbose output for troubleshooting
./builddir/src/uzairaistudio --verbose
```

### Method 3: Check if installed system-wide
```bash
# If you installed it, you can run from anywhere
uzairaistudio
```

## 📁 What You'll Find After Building

After successful compilation, you'll have:

- **Main executable**: `builddir/src/uzairaistudio`
- **Helper executables**:
  - `builddir/src/uzairaistudio-profile-migrator`
  - `builddir/src/uzairaistudio-search-provider`
  - `builddir/src/uzairaistudio-webapp-provider`
- **Desktop integration files** in `builddir/data/`
- **Icons and resources** compiled into the binary

## 🐛 Troubleshooting

### Build fails with missing dependencies:
```bash
# Check what's missing
meson setup builddir --wipe
```

### Runtime issues:
```bash
# Run with debug output
G_MESSAGES_DEBUG=all ./builddir/src/uzairaistudio
```

### Check executable info:
```bash
# Verify the binary exists and has correct permissions
ls -la ./builddir/src/uzairaistudio
file ./builddir/src/uzairaistudio
```

## ✅ Success Indicators

When everything works correctly:
1. **Build completes** without errors
2. **Executable exists**: `./builddir/src/uzairaistudio`
3. **Browser launches** with UZAIR AI STUDIO branding
4. **Custom splash screen** appears on startup
5. **Icons and UI** show your custom branding

## 🖥️ Desktop Integration

After installation, the browser will appear in:
- **Application menu** as "UZAIR AI STUDIO"
- **File associations** for web content
- **Default browser** selection options

## 📝 Build Output Example

Successful build will show:
```
[1/234] Compiling C object src/uzairaistudio...
[2/234] Linking target src/uzairaistudio
...
[234/234] Linking target builddir/src/uzairaistudio
Build completed successfully!
```

## 🏃‍♂️ Quick Start Script

Save this as `quick-build.sh`:
```bash
#!/bin/bash
echo "🏗️ Building UZAIRAISTUDIO Browser..."
meson setup builddir --wipe
ninja -C builddir
echo "✅ Build complete! Run with: ./builddir/src/uzairaistudio"
```

Make executable and run:
```bash
chmod +x quick-build.sh
./quick-build.sh
```
