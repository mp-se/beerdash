# Configuration file for the Sphinx documentation builder.
# https://www.sphinx-doc.org/en/master/usage/configuration.html

project = 'BeerDash'
copyright = '2026, Magnus Persson'
author = 'Magnus Persson'

# The full version, including alpha/beta/rc tags
release = '0.1.0'

extensions = [
  'sphinx_copybutton',
  'sphinx_design'
]

templates_path = ['_templates']
exclude_patterns = []

# -- Options for HTML output -------------------------------------------------
html_theme = 'shibuya'
html_logo = "images/beerdash_logo.png"
html_favicon = "images/beerdash_logo_s.png"
html_title = "BeerDash v0.1.0"

html_static_path = ['_static']
html_css_files = ['custom.css']

html_show_sourcelink = False
html_show_sphinx = True
