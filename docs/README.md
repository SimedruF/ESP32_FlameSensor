# KY-026 Flame Sensor Documentation

This folder contains the technical documentation for the KY-026 Flame Sensor with ESP32 integration.

## 📄 Available Documents

### English Version
- **HTML:** [KY026_FlameSensor_EN.html](KY026_FlameSensor_EN.html)
- **PDF:** [KY026_FlameSensor_EN.pdf](KY026_FlameSensor_EN.pdf)

### Romanian Version (Versiunea Română)
- **HTML:** [KY026_FlameSensor_RO.html](KY026_FlameSensor_RO.html)
- **PDF:** [KY026_FlameSensor_RO.pdf](KY026_FlameSensor_RO.pdf)

## 📚 Documentation Contents

Both documents include:

1. **Introduction** - Overview of the KY-026 sensor module
2. **Technical Specifications** - Detailed sensor parameters
3. **Operating Principle** - How the infrared flame detection works
4. **ESP32 Connection** - Complete wiring diagram and pin configuration
5. **Sample Code** - Syntax-highlighted C++ code with line numbers
6. **Typical Applications** - Common use cases and implementations
7. **Best Practices** - Calibration and signal processing tips
8. **Troubleshooting** - Common issues and solutions

## 🔄 Regenerating PDFs

To regenerate the PDF files from the HTML sources, run the generation script from the project root:

```bash
./generate_pdf.sh
```

### Requirements
- **Chromium browser** must be installed
- Run from the project root directory

### Script Features
- ✓ Generates both English and Romanian PDFs
- ✓ Color-coded output messages
- ✓ File size reporting
- ✓ Error checking and validation
- ✓ Automatic directory handling

## 📖 Viewing Documents

### HTML Files
Open directly in any web browser:
```bash
firefox docs/KY026_FlameSensor_EN.html
# or
chromium docs/KY026_FlameSensor_RO.html
```

### PDF Files
Open with any PDF reader:
```bash
evince docs/KY026_FlameSensor_EN.pdf
# or
xdg-open docs/KY026_FlameSensor_RO.pdf
```

## 🎨 Features

- Professional layout optimized for A4 printing
- Syntax-highlighted code blocks (VS Code Dark theme)
- Line-numbered code examples
- Connection diagram with visual schematic
- Comprehensive pin tables
- Warning and info boxes
- Technical specifications table

---

**Project:** ESP32 Flame Sensor Monitor  
**Repository:** [github.com/SimedruF/ESP32_FlameSensor](https://github.com/SimedruF/ESP32_FlameSensor)  
**Documentation Version:** 1.0
