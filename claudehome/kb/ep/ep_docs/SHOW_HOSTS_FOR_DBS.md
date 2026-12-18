---
name: SHOW_HOSTS_FOR_DBS
kind: event_processor
category: Other
source: ep_guide/EP/SHOW_HOSTS_FOR_DBS.htm
---

# SHOW_HOSTS_FOR_DBS

**Type:** Other

**Description:** Shows all the hosts on which each database physically resides. If the <TICK_SERVERS> section exists in the locator, then databases on the specified hosts are also considered.

Output ticks have the following fields:

- DB_NAME
- SERVER_ADDRESS
- INTERMEDIATE_SERVER_ADDRESSES

Output ticks are grouped by databases. The order depends on how locations are specified in the locator, and on the depth of hosts from the initial host. If the database is local, then SERVER_ADDRESS is populated with hostname:0. INTERMEDIATE_SERVER_ADDRESSES shows the path from the first tick server to the last one. The server on which the query begins to execute (as determined by the symbol used for the query) is not included into the INTERMEDIATE_SERVER_ADDRESSES.

For virtual databases, this EP shows the hosts for all underlying real databases.

Python class name: ShowHostsForDbs

**Output:** A tick for each database for each host.

**Example output:**

```
1070289000000,F,Milkyway2:43052,Milkyway2:57958->Milkyway2:43052,LOCAL::,SHOW_HOSTS_FOR_DBS1070289000000,F,Milkyway2:58058,Milkyway2:57958->Milkyway2:58058,LOCAL::,SHOW_HOSTS_FOR_DBS1070289000000,LOCAL_DB,Milkyway2:57958,Milkyway2:57958,LOCAL::,SHOW_HOSTS_FOR_DBS1070289000000,LOCAL_VIRTUAL_DB,Milkyway2:43052,Milkyway2:57958->Milkyway2:43052,LOCAL::,SHOW_HOSTS_FOR_DBS1070289000000,LOCAL_VIRTUAL_DB,Milkyway2:58058,Milkyway2:57958->Milkyway2:58058,LOCAL::,SHOW_HOSTS_FOR_DBS1070289000000,LOCAL_VIRTUAL_DB,Milkyway2:53039,Milkyway2:57958->Milkyway2:53039,LOCAL::,SHOW_HOSTS_FOR_DBS1070289000000,REMOTE_VIRTUAL_DB,Milkyway2:50743,Milkyway2:57958->Milkyway2:50743,LOCAL::,SHOW_HOSTS_FOR_DBS1070289000000,REMOTE_VIRTUAL_DB,Milkyway2:58058,Milkyway2:57958->Milkyway2:50743->Milkyway2:58058,LOCAL::,SHOW_HOSTS_FOR_DBS1070289000000,VIRTUAL_DB1,Milkyway2:57958,Milkyway2:57958,LOCAL::,SHOW_HOSTS_FOR_DBS1070289000000,VIRTUAL_DB1,Milkyway2:43052,Milkyway2:57958->Milkyway2:43052,LOCAL::,SHOW_HOSTS_FOR_DBS1070289000000,VIRTUAL_DB1,Milkyway2:58058,Milkyway2:57958->Milkyway2:58058,LOCAL::,SHOW_HOSTS_FOR_DBS
```
