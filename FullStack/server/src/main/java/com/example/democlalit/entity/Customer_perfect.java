package com.example.democlalit.entity;

import jakarta.persistence.Entity;
import lombok.*;

import java.time.LocalDate;
import java.util.List;

@NoArgsConstructor
@AllArgsConstructor
@ToString(callSuper = true)
@Data
@Entity
public class Customer_perfect extends Custemer_based {

  private int discount_percentages;

  public Customer_perfect(int id,
                          Credentional credentional,
                          String name,
                          LocalDate date,
                          String gender,
                          List<Meet> queueToDoctorList,
                          int discount_percentages) {
    super(id, credentional, name, date, gender, queueToDoctorList);
    this.discount_percentages = discount_percentages;
  }
}
