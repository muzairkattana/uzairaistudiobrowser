# 🎨 ICON REPLACEMENT GUIDE - GNOME Web

## 📍 Files to Replace:

### 1. Main Application Icon (Color)
**Location:** `data/icons/hicolor/scalable/apps/org.gnome.Epiphany.svg`
- **Size:** 128x128px (scalable)
- **Style:** Full color, detailed design
- **Usage:** App launcher, dock, file manager

### 2. Symbolic Icon (Monochrome)  
**Location:** `data/icons/hicolor/symbolic/apps/org.gnome.Epiphany-symbolic.svg`
- **Size:** 16x16px (scalable)
- **Style:** Simple monochrome (`fill="#2e3436"`)
- **Usage:** Title bars, status areas, notifications

## 🎨 Design Requirements:

### Main Icon:
```xml
<?xml version="1.0" encoding="UTF-8"?>
<svg height="128px" viewBox="0 0 128 128" width="128px" xmlns="http://www.w3.org/2000/svg">
  <!-- Your custom logo here -->
  <!-- Can use colors, gradients, complex shapes -->
</svg>
```

### Symbolic Icon:
```xml
<?xml version="1.0" encoding="UTF-8"?>
<svg width="16" height="16" xmlns="http://www.w3.org/2000/svg">
  <!-- Simple shapes only -->
  <!-- Use fill="#2e3436" for all paths -->
</svg>
```

## 🛠️ Steps to Replace:

1. **Create/Edit Your Icons** using:
   - Inkscape (Free)
   - Adobe Illustrator  
   - Figma (Free)
   - Canva (export as SVG)

2. **Save as SVG** with exact names:
   - `org.gnome.Epiphany.svg` 
   - `org.gnome.Epiphany-symbolic.svg`

3. **Replace Files** in the respective directories

4. **Rebuild** the application:
```bash
cd build
ninja
```

## 📋 Icon Checklist:

### Main Icon ✓
- [ ] 128x128px canvas
- [ ] SVG format
- [ ] Colorful and detailed
- [ ] Named correctly
- [ ] Placed in scalable/apps/

### Symbolic Icon ✓
- [ ] 16x16px canvas
- [ ] SVG format
- [ ] Monochrome (#2e3436)
- [ ] Simple design
- [ ] Named correctly  
- [ ] Placed in symbolic/apps/

## 🚀 After Replacement:

Your new icons will appear in:
- Application launcher
- Dock/taskbar
- Window title bars
- System notifications
- File manager
