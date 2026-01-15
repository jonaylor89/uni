# Image Analysis Monorepo

This monorepo contains a collection of image analysis projects, likely developed for CMSC 630. The projects cover various aspects of computer vision, including image filtering, segmentation, and classification of cell images.

## Projects

### 1. [Image Classification](./image-classification)
**Goal:** Classify cell images into types (cyl, inter, let, mod, para, super, svar).  
**Method:** Feature extraction (Area, Entropy, Histogram Mean, Enclosing Circle Radius) followed by K-Nearest Neighbors (KNN) classification with k-fold cross-validation.  
**Key Features:**
*   Preprocessing and feature extraction pipeline.
*   KNN classification from scratch.
*   Parallel processing for image batches.

### 2. [Image Filters](./image-filters)
**Goal:** Apply a suite of image processing operations and filters to batches of images.  
**Features:**
*   **Noise:** Salt & Pepper, Gaussian.
*   **Filters:** Linear, Median.
*   **Histogram Operations:** Calculation, Equalization.
*   **Analysis:** Mean Squared Error (MSE), Image Quantization.
*   **Output:** Generates processed images and histogram plots.

### 3. [Image Segmentation](./image-segmentation)
**Goal:** Segment images using various techniques.  
**Features:**
*   **Edge Detection:** Canny edge detection.
*   **Morphological Operations:** Dilation, Erosion.
*   **Segmentation:** Histogram Thresholding, Histogram Clustering.

## Technologies

All projects share a common technical stack focused on performance and ease of development:

*   **Language:** Python
*   **Math/Arrays:** `numpy` for efficient array manipulations.
*   **Performance:** `numba` for Just-In-Time (JIT) compilation of heavy mathematical functions.
*   **CLI:** `click` for command-line interface creation.
*   **Configuration:** `toml` for managing project settings.
*   **Plotting:** `matplotlib` (specifically in `image-filters`).
*   **Dependency Management:** `pipenv` / `uv` / `pip`.

## Usage

Each project resides in its own directory and contains its own `README.md` with specific installation and usage instructions. generally, you can navigate to a project directory and follow the setup steps (usually involving installing dependencies via `pipenv` or `uv` and running `main.py`).

```bash
# Example: Running the image-classification project
cd image-classification
# Follow instructions in image-classification/README.md
```
