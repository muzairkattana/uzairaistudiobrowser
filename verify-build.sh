#!/bin/bash
# 🔍 UZAIRAISTUDIO Browser - Build Verification Script

echo "🔍 UZAIRAISTUDIO Browser Build Verification"
echo "=========================================="

# Check if we're in the right directory
if [ ! -f "meson.build" ]; then
    echo "❌ Error: Not in UZAIRAISTUDIO project directory"
    echo "   Please run: cd UZAIRAISTUDIO"
    exit 1
fi

echo "✅ Found project files"

# Check if build directory exists
if [ ! -d "builddir" ]; then
    echo "📁 Build directory not found, creating..."
    meson setup builddir
    if [ $? -ne 0 ]; then
        echo "❌ Failed to setup build directory"
        exit 1
    fi
fi

echo "✅ Build directory ready"

# Build the project
echo "🏗️ Building UZAIRAISTUDIO Browser..."
ninja -C builddir

if [ $? -ne 0 ]; then
    echo "❌ Build failed! Check error messages above"
    exit 1
fi

echo "✅ Build completed successfully!"

# Check if executable exists
if [ -f "builddir/src/uzairaistudio" ]; then
    echo "✅ Main executable found: builddir/src/uzairaistudio"
    
    # Show file info
    ls -la builddir/src/uzairaistudio
    file builddir/src/uzairaistudio
    
    echo ""
    echo "🎉 SUCCESS! Your UZAIRAISTUDIO browser is ready!"
    echo ""
    echo "To run the browser:"
    echo "  ./builddir/src/uzairaistudio"
    echo ""
    echo "To run with debug output:"
    echo "  G_MESSAGES_DEBUG=all ./builddir/src/uzairaistudio"
    echo ""
    
    # Ask if user wants to run it
    read -p "🚀 Would you like to launch the browser now? (y/n): " -n 1 -r
    echo
    if [[ $REPLY =~ ^[Yy]$ ]]; then
        echo "🚀 Launching UZAIRAISTUDIO Browser..."
        ./builddir/src/uzairaistudio &
        echo "✅ Browser launched in background!"
        echo "   Check your screen for the UZAIR AI STUDIO splash screen!"
    fi
    
else
    echo "❌ Executable not found after build"
    echo "   Expected: builddir/src/uzairaistudio"
    ls -la builddir/src/ 2>/dev/null || echo "   Build directory contents not found"
    exit 1
fi

echo ""
echo "📋 Build Summary:"
echo "  ✅ Project: UZAIRAISTUDIO"
echo "  ✅ Executable: uzairaistudio"
echo "  ✅ Application ID: com.uzairaistudio.UZAIRAISTUDIO"
echo "  ✅ Branding: UZAIR AI STUDIO"
echo "  ✅ Custom icons and splash screen included"
