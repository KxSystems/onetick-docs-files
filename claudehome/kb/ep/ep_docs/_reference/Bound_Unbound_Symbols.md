---
name: Bound_Unbound_Symbols
kind: reference
category: Guide
source: ep_guide/EP/Bound_Unbound_Symbols.htm
---

# Bound_Unbound_Symbols

In a query, each leg of the query needs to identify the time series that it will be reading. Identification of the ticks that are "interesting" requires the following:

- **Start and end times of the ticks:** Usually specified as the query start/end time
- **The tick type:** Usually specified in the "Tick type" field of the node at the top of the graph for this leg
- **DB name and symbol:** These are usually provided in a symbol list (or an eval() function that returns a list of symbols)

There are two types of symbol lists—bound symbol lists and unbound symbol lists.

## Unbound symbols

For unbound symbols, the whole query is cloned per symbol and each copy of the query runs independently. If you use the API (or a utility) to override the symbol list, these symbols are replaced for the duration of the execution of the query.

The mechanics of setting up an unbound symbol list are as follows:

- **For a Graph query:** Click the **Security list** button in the upper-right corner of the Graph Editor in OneTick Display or the **Bound symbol list** button in the upper-right corner of a node in OneTick Query Designer and set up the symbols (or an **eval()** function to generate the symbols).
- **For a Chain query:** Specify the symbols (or an **eval()** function to generate the symbols) in the **Select securities** screen before you enter the query.

## Bound symbols

For bound symbols, right-click the node in the Graph Editor, select **Bind Security List** from the pop-up menu, and enter one of the following in the **Binding Security List **window that appears:

- A single symbol
- A list of symbols
- A query parameter (that is $SYMBOL1) that will provide a symbol when the parameter is evaluated
- An eval() function to generate a list of symbols

If you bind a security to a single leg of a graph while having the remaining legs without any bound symbols, the graph will be cloned once per symbol in the unbound symbol list and the legs with no bound symbols will get their ticks from the unbound symbol while the leg with the bound symbol will get its ticks from the bound symbol. Using the API (or any utility), you will not be able to override the symbol list because the compiler doesn't know if you want to override the bound symbol list or the unbound symbol list.

If all of the legs in a query are bound to individual symbols (or $parameters) then you cannot use an unbound symbols list - there is nowhere to send the ticks from the unbound symbol list.

If you bind a list of symbols to a node, then all of the nodes above the bound node are cloned once per symbol and each clone is connected as an input to the node with the bound list. If the node with the bound list is at the top of the graph, then it is the equivalent of having a PASSTHROUGH node before this node (which will get cloned once per symbol and set up as an input to the node with the bound list). If the node with the bound list is a PRESORT node, then each of the cloned legs will run independently (i.e., in multiple threads) and the ticks will be combined by the PRESORT node into a single stream. For all other nodes with a bound list, you end up with a single graph analyzing many securities with no opportunities for parallelism. If you use the API (or a utility) to override the symbol list and the graph has only the single list bound to a single node, the list of symbols will override the ones specified in the .otq file. This option is often used when trying to "replay the market."

If you have a query that uses both an unbound symbol list and a bound symbol list, but the bound symbol list is an eval() with a parameter of SYMBOL_NAME=_SYMBOL_NAME, then the eval will be run once per symbol in the unbound symbol list. If you use the API to override the symbol list for this case, you will be overriding the unbound symbol list. This option is often used when writing a query for indices (or options on underliers). The unbound symbol list refers to the index symbol (or the underlier) and the eval() finds all of the index constituents (or options) that the symbol implies.
