---
name: DLIB_CLUSTERING_K_MEANS_WITH_RADIAL_BASIS_KERNEL
kind: event_processor
category: Other
source: ep_guide/EP/ML/DLIB_CLUSTERING_K_MEANS_WITH_RADIAL_BASIS_KERNEL.htm
---

# DLIB_CLUSTERING_K_MEANS_WITH_RADIAL_BASIS_KERNEL

**Type:** Other

**Description:** This clustering EP uses DLIB library implementation of a kernelized k-means clustering algorithm. The k-means clustering algorithm is configured to use radial basis kernel.

In order to enable the event processor, please add LOAD_ML_DLIB_UDEPS=true to your ONE_TICK_CONFIG file. Please check compatibility to see if the EP is supported in your distribution.

Python class name: Ml_dlibClusteringKMeansWithRadialBasisKernel

**Input:** A time series of ticks containing configured feature fields.

**Output:** A time series of ticks with additional field which will carry cluster identifier.

**Parameters:** The EP supports following set of parameters, the description of the common parameters can be found [here](../_reference/MLAlgorithmsInOneTick.md):

- [**FEATURES_FIELD_NAMES**](../_reference/MLAlgorithmsInOneTick.md) (string)
- **RBF_GAMMA_VALUE** (double) - The Gamma value for Radial Basis kernel. Intuitively, the gamma parameter defines how far the influence of a single training example reaches, with low values meaning 'far' and high values meaning 'close'. Default: 0.01
- **MAX_DICTIONARY_SIZE** (long) - The maximum number of dictionary vectors this object will use at a time. Default: 1000000
- **NUM_CLUSTERS** (int) - The desired number of clusters. Default: 2

**Examples:** See the k_means example in ml_dlib_clusterization.otq.

Machine Learning event processors

[Catalog of built-in event processors](../_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](../_reference/BuiltIn.md)

Tags: ml, machine learning, clusterization
