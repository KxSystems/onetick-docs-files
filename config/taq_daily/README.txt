This is a normalization for NYSE TAQ pipe-delimited data, starting from specification 2.2a onwards.

This normalization loads the symbol names as they are in the pipe-delimited data, without padding the prefixes with spaces to make them backwards compatible with the older (binary) format. 
For backwards compatible loading please take a look at the other normalization in taq_daily_bc. 
More details can be found in the document TAQ_text_data_loading.html.