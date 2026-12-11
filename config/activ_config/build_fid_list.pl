#!/usr/bin/perl

=pod

Script to create fid file that can be passed to -mapfile option of rt_text_dump
e.g.
./build_fid_list.pl ~/dev/3rd_party/ActivOnePlatformSdk_1.9.13.1_x86-64_rhel7_gcc48_cxx11/include/ActivOneApi/MarketData/FieldIds.h > fids.txt

=cut


sub convert_underscored_to_first_letter_capitalized_string
{
    my ($str) = @_;

    # Convert HELLO_WORLD to HelloWorld
    my @tokens = split /_/, $str;

    my $new_str = "";
    for (my $i = 0; $i < scalar(@tokens); $i++)
    {
        $new_str .= ucfirst(lc($tokens[$i]));
    }

    return $new_str;
}

sub print_dictionary_line
{
    my ($mnemonic, $descr, $id) = @_;
    
    if (length($mnemonic) > 35)
    {
        printf "%s\t%s\t%d\n", $mnemonic, $descr, $id;
    }
    else
    {
        printf "%-35s %-35s %d\n", $mnemonic, $descr, $id;
    }
}

if (!$ARGV[0])
{
    die "Please pass FieldsIds.h from Activ SDK to this script\n";
    exit 1;
}
my $input_file = $ARGV[0];

open (my $fh, "<$input_file") || die "Can not open file $input_file:$!\n";

my $ids = {};

while (<$fh>)
{
    if (/FID_/)
    {
        if (/(FID_\S*)\s*=\s*(\d+)/)
        {
            my $mnemonic = $1;
            my $id = $2;
            my $name = substr $mnemonic, 4;
            my $descr = convert_underscored_to_first_letter_capitalized_string($name);

            my $info = {};
            $info->{mnemonic} = $mnemonic;
            $info->{id} = $id;
            $info->{descr} = $descr;
            $ids->{$id} = $info;
        }
        else
        {
            print STDERR "Can not parse line: $_";
        }
    }
}

# Print all fids from Activ header

print "\n";
print "# Fids from Activ header file\n";
print "\n";

for my $key ( sort { $a <=> $b } keys %$ids ) 
{
    my $info = $ids->{$key};
    my $quoted_descr = "\"". $info->{descr} . "\"";

    print_dictionary_line($info->{mnemonic}, $quoted_descr, $info->{id});
}

# Print OneTick order book fids

print "\n";
print "# OneTick order book fids\n";
print "\n";

print "FID_ONETICK_PRICE_FID           \"OT_OrderPrice\"             -11\n";
print "FID_ONETICK_SIZE_FID            \"OT_OrderSize\"              -12\n";
print "FID_ONETICK_SIDE_FID            \"OT_OrderSide\"              -13\n";
print "FID_ONETICK_NUM_ENTRIES_FID     \"OT_OrderNumEntries\"        -15\n";
print "FID_ONETICK_RECORD_TYPE_FID     \"OT_RecordType\"             -16\n";
print "FID_ONETICK_EXCHANGE_TIME_FID   \"OT_ExchangeTime\"           -17\n";
print "FID_ONETICK_TICK_STATUS_FID     \"OT_TickStatus\"             -18\n";
print "FID_ONETICK_ORDER_ID_FID        \"OT_OrderID\"                -19\n";
print "FID_ONETICK_FLAGS               \"OT_flags\"                  -20\n";
print "FID_ONETICK_TABLE_NUMBER        \"OT_TableNumber\"            -21\n";
print "FID_ONETICK_IS_NEW_SYMBOL       \"OT_IsNewSymbol\"            -22\n";

print "\n";
print "# Activ permission id fids\n";
print "\n";

print "FID_ACTIV_PERMISSION_ID         \"ACTIV_PERMISSION_ID\"       -40\n";
print "FID_ACTIV_PERMISSION_LEVEL      \"ACTIV_PERMISSION_LEVEL\"    -41\n";

print "\n";
print "# AOP update header fields\n";
print "\n";

print "FID_AOP_UPDATE_ID                  \"AOP_UPDATE_ID\"                 -50\n";
print "FID_AOP_PERMISSION_ID              \"AOP_PERMISSION_ID\"             -51\n";
print "FID_AOP_SEQUENCE_NUMBER            \"AOP_SEQUENCE_NUMBER\"           -52\n";
print "FID_AOP_EXCH_TRASACTION_TIMESTAMP  \"AOP_EXCH_TRASACTION_TIMESTAMP\" -53\n";
print "FID_AOP_SOURCE_TIMESTAMP           \"AOP_SOURCE_TIMESTAMP\"          -54\n";
print "FID_AOP_GATEWAY_TIMESTAMP          \"AOP_GATEWAY_TIMESTAMP\"         -55\n";

print "\n";
print "# OneTick order book fids for AOP MBO data\n";
print "\n";
print "FID_OT_AOP_BOOK_RECORD_TYPE     \"OT_AopBookRecordType\"      -70\n";
print "FID_OT_AOP_MAP_UPDATE_TYPE      \"OT_AopMapUpdateType\"       -71\n";
print "FID_OT_AOP_MAP_KEY              \"OT_AopMapKey\"              -72\n";

print "\n";
print "# activ kafka header fids\n";
print "\n";

print "FID_ACTIV_KAFKA_OMDSEQ          \"ACTIV_KAFKA_OMDSEQ\"        -99\n";
print "FID_ACTIV_KAFKA_MESSAGE_TYPE    \"ACTIV_KAFKA_MESSAGE_TYPE\"  -500\n";
print "FID_ACTIV_KAFKA_VERSION         \"ACTIV_KAFKA_VERSION\"       -501\n";
print "FID_ACTIV_KAFKA_TIMESTAMP       \"ACTIV_KAFKA_TIMESTAMP\"     -502\n";
print "FID_ACTIV_KAFKA_TOPIC_TYPE      \"ACTIV_KAFKA_TOPIC_TYPE\"    -503\n";
print "FID_ACTIV_KAFKA_UPDATE_TYPE     \"ACTIV_KAFKA_UPDATE_TYPE\"   -504\n";
print "FID_ACTIV_KAFKA_DATA_SOURCE     \"ACTIV_KAFKA_DATA_SOURCE\"   -505\n";
print "FID_ACTIV_KAFKA_TABLE_NUMBER    \"ACTIV_KAFKA_TABLE_NUMBER\"  -506\n";
print "FID_ACTIV_KAFKA_UPDATE_ID       \"ACTIV_KAFKA_UPDATE_ID\"     -507\n";
print "FID_ACTIV_KAFKA_PERMISSION_ID   \"ACTIV_KAFKA_PERMISSION_ID\" -508\n";
print "FID_ACTIV_KAFKA_EVENT_TYPE      \"ACTIV_KAFKA_EVENT_TYPE\"    -509\n";
print "FID_ACTIV_KAFKA_SYMBOL          \"ACTIV_KAFKA_SYMBOL\"        -510\n";
print "FID_ACTIV_KAFKA_MAP_KEY         \"ACTIV_KAFKA_MAP_KEY\"       -511\n";
print "FID_ACTIV_KAFKA_PASSTHROUGH_BLOCK  \"ACTIV_KAFKA_PASSTHROUGH_BLOCK\" -512\n";
print "FID_ACTIV_KAFKA_FLAGS           \"ACTIV_KAFKA_FLAGS\"         -513\n";
print "FID_ACTIV_KAFKA_FIELD_ID_PRESENCE_INDICATOR  \"ACTIV_KAFKA_FIELD_ID_PRESENCE_INDICATOR\" -514\n";

# Print undef fids

print "\n";
print "# Fids to represent undefined state for the regular fids\n";
print "\n";

for my $key ( sort { $a <=> $b } keys %$ids ) 
{
    my $info = $ids->{$key};
    my $undef_id = -1000 - $info->{id};
    my $undef_mnemonic = $info->{mnemonic} . "_UNDEF";
    my $quoted_descr = "\"". $info->{descr} . "_undef\"";

    print_dictionary_line($undef_mnemonic, $quoted_descr, $undef_id);
}

