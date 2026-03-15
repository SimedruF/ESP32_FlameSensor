# Advanced PDF Generation System

This project includes an advanced PDF generation system that can combine multiple HTML files into a single PDF or generate individual PDFs from HTML sources.

## 📋 Scripts Available

### 1. **generate_pdf.sh** (Simple)
Basic script for quick PDF generation.

```bash
./generate_pdf.sh
```

**Features:**
- Generates English and Romanian PDFs
- Color-coded console output
- File size reporting

---

### 2. **generate_pdf_advanced.sh** (Advanced)
Full-featured script with configuration file support and HTML combining.

```bash
./generate_pdf_advanced.sh [OPTIONS] [HTML_FILES...]
```

**Features:**
- ✓ Configuration file support (JSON)
- ✓ Combine multiple HTML files into single PDF
- ✓ Command line parameter support
- ✓ Batch processing
- ✓ Color-coded progress indicators
- ✓ Error handling and validation
- ✓ Flexible output naming

## 🚀 Usage Examples

### Using Configuration File

The simplest way is to use the configuration file `pdf_config.json`:

```bash
# Generate all enabled PDFs from config
./generate_pdf_advanced.sh --all

# Use custom config file
./generate_pdf_advanced.sh --all -c my_config.json
```

### Command Line Mode

Generate PDFs directly from command line:

```bash
# Single HTML to PDF
./generate_pdf_advanced.sh -o output.pdf input.html

# Combine multiple HTML files
./generate_pdf_advanced.sh file1.html file2.html file3.html -o combined.pdf

# Multiple files from docs folder
./generate_pdf_advanced.sh docs/*.html -o complete_docs.pdf
```

### Get Help

```bash
./generate_pdf_advanced.sh --help
```

## ⚙️ Configuration File

The `pdf_config.json` file controls which documents to generate:

```json
{
  "output_dir": "docs",
  "pdf_options": {
    "no_header": true,
    "no_footer": false,
    "margin_top": "10mm",
    "margin_bottom": "10mm",
    "margin_left": "10mm",
    "margin_right": "10mm"
  },
  "documents": [
    {
      "name": "KY026_EN",
      "description": "KY-026 English Documentation",
      "html_files": [
        "docs/KY026_FlameSensor_EN.html"
      ],
      "output_pdf": "docs/KY026_FlameSensor_EN.pdf",
      "enabled": true
    },
    {
      "name": "KY026_Combined",
      "description": "Combined English and Romanian Documentation",
      "html_files": [
        "docs/KY026_FlameSensor_EN.html",
        "docs/KY026_FlameSensor_RO.html"
      ],
      "output_pdf": "docs/KY026_FlameSensor_Combined.pdf",
      "enabled": true
    }
  ]
}
```

### Configuration Fields

| Field | Type | Description |
|-------|------|-------------|
| `name` | string | Unique identifier for the document |
| `description` | string | Human-readable description |
| `html_files` | array | List of HTML files (order matters for combining) |
| `output_pdf` | string | Output PDF filename |
| `enabled` | boolean | Whether to process this document |

## 📦 Dependencies

The advanced script requires these packages:

```bash
sudo apt install chromium-browser poppler-utils jq
```

**Package details:**
- `chromium-browser` - Headless browser for HTML to PDF conversion
- `poppler-utils` - Provides `pdfunite` for combining PDFs
- `jq` - JSON parser for reading configuration files

## 🎨 Features Explained

### Single HTML → PDF
Converts one HTML file to one PDF:
```bash
./generate_pdf_advanced.sh -o doc.pdf source.html
```

### Multiple HTML → Combined PDF
Merges multiple HTML files into a single PDF document:
```bash
./generate_pdf_advanced.sh page1.html page2.html page3.html -o complete.pdf
```

**How it works:**
1. Each HTML file is converted to a temporary PDF
2. All temporary PDFs are merged using `pdfunite`
3. Temporary files are cleaned up automatically

### Batch Processing
Process multiple document sets with one command:
```bash
./generate_pdf_advanced.sh --all
```

Reads `pdf_config.json` and generates all documents marked with `"enabled": true`.

## 📊 Output Examples

### Successful Generation
```
========================================
PDF Generation from Configuration
========================================
ℹ Config file: pdf_config.json
ℹ Processing 3 enabled document(s)...

ℹ [1/3] KY026_EN - KY-026 English Documentation
✓ Generated: docs/KY026_FlameSensor_EN.pdf (544K)

ℹ [2/3] KY026_RO - KY-026 Romanian Documentation
✓ Generated: docs/KY026_FlameSensor_RO.pdf (548K)

ℹ [3/3] KY026_Combined - Combined English and Romanian
ℹ Combining 2 HTML files into single PDF...
ℹ Processing [1/2]: KY026_FlameSensor_EN.html
✓ Generated temporary PDF: temp_001.pdf
ℹ Processing [2/2]: KY026_FlameSensor_RO.html
✓ Generated temporary PDF: temp_002.pdf
ℹ Merging PDFs...
✓ Combined PDF created: docs/KY026_FlameSensor_Combined.pdf (1.0M)

========================================
PDF Generation Complete!
========================================
```

## 🔧 Customization

### Add New Documents

Edit `pdf_config.json` and add new entries:

```json
{
  "name": "my_doc",
  "description": "My Custom Document",
  "html_files": ["path/to/file1.html", "path/to/file2.html"],
  "output_pdf": "output/my_combined.pdf",
  "enabled": true
}
```

### Change PDF Options

Modify the `pdf_options` section in `pdf_config.json`:
```json
"pdf_options": {
  "no_header": true,
  "no_footer": true,
  "margin_top": "15mm",
  "margin_bottom": "15mm"
}
```

## 🐛 Troubleshooting

### Missing Dependencies
```
✗ Missing dependencies: jq poppler-utils
Install with: sudo apt install jq poppler-utils
```

**Solution:** Install the required packages.

### HTML File Not Found
```
✗ HTML file not found: docs/missing.html
```

**Solution:** Check file paths in configuration are correct and relative to project root.

### PDF Generation Failed
```
✗ Failed to generate PDF from: file.html
```

**Solution:** 
- Check HTML file is valid
- Ensure images referenced in HTML exist
- Try opening HTML in browser to verify it renders correctly

## 📝 Best Practices

1. **Use Relative Paths:** All paths in config should be relative to project root
2. **Test HTML First:** Open HTML in browser before generating PDF
3. **Check File Sizes:** Large PDFs may indicate image optimization needed
4. **Version Control:** Keep `pdf_config.json` in git for reproducibility
5. **Backup PDFs:** Generated PDFs can be excluded from git (add to `.gitignore`)

## 🔄 Workflow

**Typical workflow for documentation updates:**

```bash
# 1. Edit HTML files in docs/
vim docs/KY026_FlameSensor_EN.html

# 2. Preview in browser
firefox docs/KY026_FlameSensor_EN.html

# 3. Generate PDFs
./generate_pdf_advanced.sh --all

# 4. Verify output
ls -lh docs/*.pdf
```

## 📚 File Structure

```
ESP32_FlameSensor/
├── generate_pdf.sh                 # Simple generation script
├── generate_pdf_advanced.sh        # Advanced script with config support
├── pdf_config.json                 # Configuration file
├── PDF_GENERATION.md              # This documentation
└── docs/
    ├── KY026_FlameSensor_EN.html  # English HTML source
    ├── KY026_FlameSensor_EN.pdf   # Generated English PDF
    ├── KY026_FlameSensor_RO.html  # Romanian HTML source
    ├── KY026_FlameSensor_RO.pdf   # Generated Romanian PDF
    ├── KY026_FlameSensor_Combined.pdf  # Combined PDF
    └── README.md                   # Docs folder README
```

---

**Project:** ESP32 Flame Sensor Monitor  
**Repository:** [github.com/SimedruF/ESP32_FlameSensor](https://github.com/SimedruF/ESP32_FlameSensor)  
**Documentation Version:** 1.0
