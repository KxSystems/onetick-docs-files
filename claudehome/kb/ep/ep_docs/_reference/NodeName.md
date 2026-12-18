---
name: NodeName
kind: reference
category: Guide
source: ep_guide/EP/NodeName.htm
---

# NodeName

Node name is an identifier for the node. It has two applications:

- Some event processors that take multiple inputs, like [JOIN](../JOIN.md), needs to distinguish between the inputs. In this case, the nodes feeding data to the event processor need to be named. The names are then specified to the event processor.

See JOIN_EXAMPLES.otq.

- Node name can be used to distinguish outputs of the query.

See the output_names example in node_name_examples.otq, inc which node names are used to name the output series uniquely.
