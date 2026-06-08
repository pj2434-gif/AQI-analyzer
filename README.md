# Air Quality Index (AQI) Data Analyzer

### Overview
A command-line C++ application designed to process environmental data. The program parses raw indoor/outdoor sensor log files, classifies air quality indexes into standardized health hazard categories (ranging from 'Good' to 'Severe'), and generates formatted data reports.

###  Key Features
* **File Processing Framework:** Automatically filters skip-headers and handles data type validation for corrupted or non-numeric entries.
* **Formatted Document Generation:** Utilizes `iomanip` streams to build perfectly aligned, human-readable data tables exported directly to `.txt`.
* **Interactive Management Interface:** Features a fully robust CLI loop allowing real-time switching between file processing, data viewing, and safe program termination.

###  Tech Stack & Concepts
* **Language:** C++
* **Core Libraries:** `<fstream>`, `<iomanip>`, `<iostream>`
* **Concepts:** Stream Error Handling, Data Classification, Output Formatting

