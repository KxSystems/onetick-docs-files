use omd;

##############################################################
#      ExampleUtil
#
# Some classes and functions to use in omd examples
##############################################################

package ExampleUtil;

#-------------------------------------------------------------
# Return string representation of DataType::data_type_t enumerator
#-------------------------------------------------------------
our @DataType = ('INT8','INT16','INT32','INT64','STRING','FLOAT','DOUBLE','UINT32','TIME32','TIME_MSEC64','MSEC_DAY_OFFSET','VARIABLE','VARIABLE_NUMERIC','VARSTRING','TYPE_TIME_NSEC64');
our $sDataType = @DataType-1;

sub DataType_to_string
{
	my $type = shift;
	#print $type, " ",$omd::DataType::TYPE_STRING, " ";
	$type = $type-1;
	if($type<0 || $type>$sDataType) {
		return 'UNKNOWN';
	}
	else {
		return $DataType[$type];
	}
}

#-------------------------------------------------------------
# Return string representation of DataQualityType enumerator
#-------------------------------------------------------------
our @DataQualityType = ('OK','STALE','MISSING','PATCHED','MOUNT_BAD','DISCONNECT','COLLECTOR_FAILURE'); 
our $sDataQualityType = @DataQualityType-1;

sub DataQualityType_to_string
{
	print $omd::DataType::TYPE_FLOAT
	my $type = shift;
	$type = $type-1;
	if($type<0 || $type>$sDataQualityType) {
		return 'UNKNOWN';
	}
	else {
		return $DataQualityType[$type];
	}
}

1;



