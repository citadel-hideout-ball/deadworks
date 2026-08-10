using System;
using System.Collections;
using System.Collections.Generic;
using System.Reflection.Metadata;
using System.Xml;
using static CMsgMatchMetaDataContents.Types;
using static CMsgSteamLearn_InferenceMetadata_Response.Types.CompactTable.Types;
using static System.Runtime.InteropServices.JavaScript.JSType;
namespace DeadworksManaged.Api;

/// <summary>
/// Wraps the native CTakeDamageInfo damage descriptor. Can be owned (created via constructor, must be Disposed)
/// or non-owning (obtained from an OnTakeDamage hook). Exposes attacker, inflictor, ability, damage amount, type, and flags.
/// </summary>
public sealed unsafe class BotCommander
{
    //NativeInterop.SellItem
    public void BotControl(
        int entity_handle, int ticks, int shoot = 0, int alt_fire = 0, int foward = 0,
        int right = 0, int left = 0, int backwards = 0, int jump = 0, int crouch = 0,
        int ability_1 = 0, int aim_x = 0, int aim_y = 0, int ability_2 = 0,
        int ability_3 = 0, int ability_4 = 0, int item_1 = 0, int item_2 = 0
        , int item_3 = 0, int item_4 = 0, int alt_cast = 0, int reload = 0,
        int cosmetic = 0, int parry = 0, int dash = 0, int zipline = 0, int melee = 0,int? x_view_angle =null,
        int? y_view_angle = null
        )
    {
        int y_checker = 0;
        int x_checker = 0;
        int int_x_view_angle = 0;
        int int_y_view_angle = 0;
        if (y_view_angle == null) { int_x_view_angle = 0; }
        if (x_view_angle == null) { int_y_view_angle = 0; }
        if (y_view_angle != null) { y_checker = 1; }
        if (x_view_angle != null) { x_checker = 1; }

        if (x_view_angle.HasValue)
            int_x_view_angle = x_view_angle.Value;

        if (y_view_angle.HasValue)
            int_y_view_angle = y_view_angle.Value;
       
        int values_120 = 0;
        int values_121 = 0;
        int values_122 = 0;
        int values_124 = 0;
        int values_125 = 0;
        int values_126 = 0;
        int values_127 = 0;
        int values_143 = 0; //zipline only command

        Dictionary<int, int[][]> a = new Dictionary<int, int[][]> {
            { 120, new int[][] { new int[] { 1, shoot }, new int[] { 4, crouch }, new int[] { 2, left }, new int[] { 16, backwards }, new int[] { 8, crouch } } } ,
            {121, new int[][] { new int[] { 4, right},new int[] {8, alt_fire},new int[] {8, crouch } } },
          { 124, new int[][] { new int[]  { 1, melee }, new int[] { 2, ability_1}, new int[] { 4, ability_2}, new int[]  { 8, ability_3} ,new int[]{16, ability_4},new int[]  {32, item_1},new int[]  {64, item_2}, new int[]  {128 ,item_3}   } },
         {125, new int[][]{ new int[]  { 1, item_4}, new int[] { 4, parry}, new int[]  { 16, dash } } },
        {126, new int[][] { new int[]  { 1, jump}, new int[] { 32, alt_cast } } },
        {127,  new int[][] {new int[]  { 32, cosmetic } } },
        {143, new int[][] {new int[] {1, zipline } } } };


        int[] outputa = new int[7]; ;
        Console.WriteLine(parry + " parry val");
        int current_accum_val = 0;
        int curr_index = 0;
        foreach (KeyValuePair<int, int[][]> entry in a)
        {
             current_accum_val = 0;
            
            for (int i = 0; i < entry.Value.Length; i++)
            {
                int[] curr_sub_list = entry.Value[i];

                // Ensure the sub-list has at least 2 elements to prevent IndexOutOfRangeException
                if (curr_sub_list != null && curr_sub_list.Length >= 2)
                {
                    int value = curr_sub_list[0];
                    int amper = curr_sub_list[1];
                    current_accum_val += value * amper;
                }
            }
            outputa[curr_index] = current_accum_val;
            curr_index = curr_index + 1;

        

        }
        NativeInterop.SetBotState(entity_handle, ticks, outputa[0], outputa[1],
                 outputa[2],
                 outputa[3], outputa[4], outputa[5], outputa[6], int_x_view_angle, int_y_view_angle, x_checker, y_checker);

    }
}
