# 🚀 HOW TO TEST YOUR UZAIR AI STUDIO BROWSER

## 🎯 **IMMEDIATE OPTIONS** (Right Now on Windows):

### ✅ **1. Web Preview (ACTIVE NOW)**
Your browser preview is now open in your default browser!
- 📁 **File**: `UZAIR_AI_STUDIO_PREVIEW.html` 
- 🎨 **Features**: Interactive UI mockup, your branding, AI button
- 🖱️ **Try**: Click AI button, focus address bar, see animations

### ✅ **2. View Your Custom Icons**
- 🎨 **Main Icon**: `data\icons\hicolor\scalable\apps\org.gnome.Epiphany.svg`
- ⚫ **Symbolic Icon**: `data\icons\hicolor\symbolic\apps\org.gnome.Epiphany-symbolic.svg`

## 🖥️ **FULL BROWSER TESTING** (Choose One):

### 🥇 **OPTION A: WSL2 (BEST for Windows)**

#### Step 1: Install WSL2
```powershell
# Run as Administrator
wsl --install
# Restart computer
```

#### Step 2: Setup Ubuntu
```bash
# After restart, in WSL Ubuntu terminal:
sudo apt update && sudo apt upgrade -y

# Install build tools
sudo apt install -y build-essential meson ninja-build pkg-config

# Install browser dependencies (one line)
sudo apt install -y libgtk-4-dev libwebkitgtk-6.0-dev libadwaita-1-dev libglib2.0-dev libgio-unix-2.0-dev libsoup-3.0-dev libsecret-1-dev libxml2-dev libsqlite3-dev libgck-2-dev libgcr-4-dev libarchive-dev libnettle8-dev libhogweed6 libjson-glib-dev libportal-gtk4-dev gstreamer1.0-plugins-base libgranite-7-dev gsettings-desktop-schemas-dev
```

#### Step 3: Copy and Build
```bash
# Copy your project to WSL
cp -r /mnt/c/Users/Lenovo/Downloads/Gnome/epiphany-main ~/uzair-ai-studio
cd ~/uzair-ai-studio

# Build your branded browser
mkdir build && cd build
meson .. --prefix=/usr/local
ninja

# Run your browser!
./src/epiphany --new-window
```

#### Step 4: Install (Optional)
```bash
# Install system-wide
sudo ninja install

# Run from anywhere
uzair-ai-studio
```

---

### 🖥️ **OPTION B: Virtual Machine**

#### Quick Setup:
1. **Download VirtualBox**: https://www.virtualbox.org/
2. **Download Ubuntu**: https://ubuntu.com/download/desktop  
3. **Create VM**: 4GB RAM, 25GB disk
4. **Install Ubuntu** in VM
5. **Follow same build steps** as WSL2

---

### ☁️ **OPTION C: Cloud Development**

#### GitPod (Free Online IDE):
1. **Push to GitHub**: Upload your project
2. **Open in GitPod**: https://gitpod.io
3. **Build in browser**: Full Linux environment
4. **Remote desktop**: View GUI through browser

---

## 📱 **TESTING CHECKLIST**

### **Visual Tests:**
- [ ] ✅ Custom logo appears in title bar
- [ ] ✅ "Uzair AI Studio" branding visible
- [ ] ✅ Modern UI with your color scheme
- [ ] ✅ Icons display properly

### **Functional Tests:**
- [ ] 🌐 Basic web browsing works
- [ ] 📑 Tabs open/close properly  
- [ ] 🔍 Address bar searches
- [ ] 📖 Bookmarks save/load
- [ ] ⚙️ Settings accessible
- [ ] 🔒 Private browsing works

### **AI Features (Future):**
- [ ] 🤖 AI assistant integration
- [ ] 🔍 Smart search suggestions
- [ ] 📊 Research tool activation
- [ ] 💡 Productivity features

## ⚡ **QUICK TEST (5 Minutes)**

If you choose WSL2:
```bash
# Minimal test build
cd ~/uzair-ai-studio
mkdir quickbuild && cd quickbuild
meson .. --buildtype=debug
ninja -j2
./src/epiphany --version  # Should show "Uzair AI Studio"
```

## 🎉 **EXPECTED RESULTS**

When you successfully run your browser, you should see:

### **✅ Window Title**: "Uzair AI Studio"
### **✅ Custom Icon**: Your AI brain logo in title bar
### **✅ Branding**: All UI elements show your brand
### **✅ Functionality**: Full web browsing capability
### **✅ WebKit Engine**: Modern rendering engine
### **✅ GNOME Integration**: Native Linux desktop feel

## 🚨 **TROUBLESHOOTING**

### **Build Errors:**
- Missing dependencies? Run `sudo apt install` commands again
- Meson errors? Try `meson .. --reconfigure`
- Permission issues? Check file ownership

### **Runtime Errors:**
- Display issues? Install `sudo apt install xvfb` for headless
- Font problems? Install `sudo apt install fonts-liberation`
- Icon missing? Check icon paths in build output

## 📞 **NEED HELP?**

If you run into issues:
1. **Check error messages** carefully
2. **Run one command at a time**
3. **Verify dependencies** are installed
4. **Try the web preview** first to see your branding

---

**🎯 Status: Your browser is ready to build and test! Choose your preferred method above.** 🚀
