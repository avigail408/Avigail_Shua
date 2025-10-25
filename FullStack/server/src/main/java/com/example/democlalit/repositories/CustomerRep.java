package com.example.democlalit.repositories;

import com.example.democlalit.entity.Custemer_based;
import com.example.democlalit.entity.Credentional;
import org.springframework.data.jpa.repository.JpaRepository;

import java.time.LocalDate;
import java.util.List;
import java.util.Optional;

public interface CustomerRep extends JpaRepository<Custemer_based, Integer> {

    boolean existsByCredentional(Credentional credentional);

    Optional<Custemer_based> findByCredentional(Credentional credentional);

    List<Custemer_based> findByNameContainingIgnoreCase(String namePart);

    List<Custemer_based> findByDateBetween(LocalDate startDate, LocalDate endDate);

    List<Custemer_based> findByGender(String gender);

    List<Custemer_based> findAllByOrderByNameAsc();

}
