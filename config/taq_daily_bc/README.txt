This is a normalization for NYSE TAQ pipe-delimited data, starting from specification 2.2a onwards.

This normalization pads the prefixes in symbol names with spaces to make them backwards compatible with the older (binary) format. 
If you are not interested in backwards compatibilty and need to load the symbols in the pip-delimited data as they are, take a look at the normalization in taq_daily. 
More details can be found in the document TAQ_text_data_loading.html.